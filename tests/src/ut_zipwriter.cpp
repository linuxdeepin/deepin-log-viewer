// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

// ============================================================
// 测试对象: ZIP 容器写入器 (application/ZipWriter.cpp)
// 覆盖: CRC-32 已知向量、XML 转义、addFile 覆盖语义、
//       saveAs ZIP 结构(local header/central directory/EOCD)、坏路径、
//       ZipStreamWriter 流式 DEFLATE 压缩条目(round-trip/混合条目/状态机)。
// 注: STORE 条目提取使用 storedzip_read_helper.h,
//     DEFLATE 条目使用本文件内的 inflate 辅助函数。
// ============================================================

#include "ZipWriter.h"
#include "storedzip_read_helper.h"
#include <QFile>
#include <QTemporaryDir>

#include <zlib.h>

#include <gtest/gtest.h>

// ------------------------------------------------------------
// ZipDetail 自由函数直测
// ------------------------------------------------------------
// crc32: RFC 3720 / zip 标准校验向量
TEST(UT_ZipWriter, ZipDetail_crc32_knownVectors)
{
    EXPECT_EQ(ZipDetail::crc32(QByteArray("")), 0x00000000u);
    EXPECT_EQ(ZipDetail::crc32(QByteArray("123456789")), 0xCBF43926u);
    EXPECT_EQ(ZipDetail::crc32(QByteArray("The quick brown fox jumps over the lazy dog")),
              0x414FA339u);
}

// crc32: 结果必须与写出的 ZIP local header 中 CRC 字段一致(首条目)
TEST(UT_ZipWriter, ZipDetail_crc32_matchesZipHeader)
{
    ZipWriter zw;
    zw.addFile("a.xml", "crc-check-data");

    QTemporaryDir dir;
    const QString path = dir.filePath("crc.zip");
    ASSERT_TRUE(zw.saveAs(path));

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();

    // local header: 签名(4) + version/flags/method/time/date(10) 后即 CRC 字段(偏移 14..17)
    const quint32 headerCrc = quint32(uchar(zip[14])) | (quint32(uchar(zip[15])) << 8)
            | (quint32(uchar(zip[16])) << 16) | (quint32(uchar(zip[17])) << 24);
    EXPECT_EQ(headerCrc, ZipDetail::crc32(utExtractStoredEntry(zip, "a.xml")));
}

// escapeXml: 五种特殊字符转义
TEST(UT_ZipWriter, ZipDetail_escapeXml_specialChars)
{
    const QString in = QString::fromUtf8("a<b>&\"c\"'d'");
    const QString expected = QString::fromUtf8("a&lt;b&gt;&amp;&quot;c&quot;&apos;d&apos;");
    EXPECT_EQ(ZipDetail::escapeXml(in), expected);
}

// escapeXml: XML 1.0 非法控制字符被丢弃,\t \n \r 保留
TEST(UT_ZipWriter, ZipDetail_escapeXml_dropsControlChars)
{
    QString in = QStringLiteral("a");
    in.append(QChar(0x01));
    in.append(QChar(0x02));
    in.append(QChar(0x09));
    in.append(QChar(0x0A));
    in.append(QChar(0x0D));
    in.append(QChar('b'));
    EXPECT_EQ(ZipDetail::escapeXml(in), QStringLiteral("a\t\n\rb"));
}

// escapeXml: 空串与纯中文不受影响
TEST(UT_ZipWriter, ZipDetail_escapeXml_plainText)
{
    EXPECT_EQ(ZipDetail::escapeXml(QString()), QString());
    const QString plain = QString::fromUtf8("日志导出");
    EXPECT_EQ(ZipDetail::escapeXml(plain), plain);
}

// ------------------------------------------------------------
// ZipWriter::addFile / saveAs
// ------------------------------------------------------------
// addFile: 同名条目覆盖而非追加
TEST(UT_ZipWriter, addFile_sameNameOverwrites)
{
    ZipWriter zw;
    zw.addFile("a.xml", "old");
    zw.addFile("a.xml", "new");

    QTemporaryDir dir;
    ASSERT_TRUE(zw.saveAs(dir.filePath("z.zip")));

    QFile f(dir.filePath("z.zip"));
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    EXPECT_EQ(utExtractStoredEntry(zip, "a.xml"), QByteArray("new"));
    // EOCD 位于尾部 22 字节,条目总数应为 1
    const int eocd = zip.size() - 22;
    const quint16 entries = quint16(uchar(zip[eocd + 10])) | (quint16(uchar(zip[eocd + 11])) << 8);
    EXPECT_EQ(entries, 1);
}

// addFile: 不同名条目顺序保留
TEST(UT_ZipWriter, addFile_multipleEntries)
{
    ZipWriter zw;
    zw.addFile("first.xml", "1");
    zw.addFile("second.xml", "2");

    QTemporaryDir dir;
    ASSERT_TRUE(zw.saveAs(dir.filePath("multi.zip")));

    QFile f(dir.filePath("multi.zip"));
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    EXPECT_EQ(utExtractStoredEntry(zip, "first.xml"), QByteArray("1"));
    EXPECT_EQ(utExtractStoredEntry(zip, "second.xml"), QByteArray("2"));
    // first 条目数据在 second 之前(local header 顺序)
    EXPECT_LT(zip.indexOf("first.xml"), zip.indexOf("second.xml"));
}

// saveAs: STORE 条目压缩标志为 0,压缩前后大小一致
TEST(UT_ZipWriter, saveAs_storedMethod)
{
    ZipWriter zw;
    zw.addFile("data.bin", "stored-content");

    QTemporaryDir dir;
    const QString path = dir.filePath("store.zip");
    ASSERT_TRUE(zw.saveAs(path));

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    // local header 偏移 8..9 为压缩方法,应为 0(STORE)
    EXPECT_EQ(quint16(uchar(zip[8])) | (quint16(uchar(zip[9])) << 8), 0);
    // 压缩大小(偏移 18..21)与解压大小(偏移 22..25)一致
    const quint32 csize = quint32(uchar(zip[18])) | (quint32(uchar(zip[19])) << 8)
            | (quint32(uchar(zip[20])) << 16) | (quint32(uchar(zip[21])) << 24);
    const quint32 usize = quint32(uchar(zip[22])) | (quint32(uchar(zip[23])) << 8)
            | (quint32(uchar(zip[24])) << 16) | (quint32(uchar(zip[25])) << 24);
    EXPECT_EQ(csize, quint32(14));   // "stored-content"
    EXPECT_EQ(csize, usize);
}

// saveAs: EOCD 与 central directory 结构一致
TEST(UT_ZipWriter, saveAs_zipStructure_eocdConsistent)
{
    ZipWriter zw;
    zw.addFile("a.xml", "aaa");
    zw.addFile("b.xml", "bbb");

    QTemporaryDir dir;
    const QString path = dir.filePath("struct.zip");
    ASSERT_TRUE(zw.saveAs(path));

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    ASSERT_GT(zip.size(), 22);

    const int eocd = zip.size() - 22;
    EXPECT_EQ(zip.mid(eocd, 4), QByteArray("PK\x05\x06", 4));
    // 条目总数(EOCD 两处)均为 2
    const quint16 entries = quint16(uchar(zip[eocd + 10])) | (quint16(uchar(zip[eocd + 11])) << 8);
    EXPECT_EQ(entries, 2);
    // cdOffset 指向 central directory 首条目签名
    const quint32 cdOffset = quint32(uchar(zip[eocd + 16])) | (quint32(uchar(zip[eocd + 17])) << 8)
            | (quint32(uchar(zip[eocd + 18])) << 16) | (quint32(uchar(zip[eocd + 19])) << 24);
    EXPECT_EQ(zip.mid(int(cdOffset), 4), QByteArray("PK\x01\x02", 4));
}

// saveAs: 空写入器也能产出有效空 ZIP(仅 EOCD)
TEST(UT_ZipWriter, saveAs_emptyWriter)
{
    ZipWriter zw;
    QTemporaryDir dir;
    const QString path = dir.filePath("empty.zip");
    EXPECT_TRUE(zw.saveAs(path));

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    EXPECT_EQ(zip.size(), 22);
    EXPECT_TRUE(zip.startsWith(QByteArray("PK\x05\x06", 4)));
}

// saveAs: 空路径与不存在目录返回 false
TEST(UT_ZipWriter, saveAs_invalidPaths_fails)
{
    ZipWriter zw;
    zw.addFile("a.xml", "x");
    EXPECT_FALSE(zw.saveAs(QString()));
    QTemporaryDir dir;
    EXPECT_FALSE(zw.saveAs(dir.filePath("no_such_dir/a/b.zip")));
}

// ------------------------------------------------------------
// ZipStreamWriter(流式 DEFLATE)
// ------------------------------------------------------------
namespace {

// 测试专用:解压 zip 条目中的 raw deflate 数据(wbits=-15)
QByteArray utInflate(const QByteArray &deflated)
{
    z_stream stream {};
    if (inflateInit2(&stream, -MAX_WBITS) != Z_OK)
        return QByteArray();
    stream.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(deflated.constData()));
    stream.avail_in = static_cast<uInt>(deflated.size());

    QByteArray out;
    QByteArray chunk(64 * 1024, Qt::Uninitialized);
    int ret = Z_OK;
    do {
        stream.next_out = reinterpret_cast<Bytef *>(chunk.data());
        stream.avail_out = static_cast<uInt>(chunk.size());
        ret = inflate(&stream, Z_NO_FLUSH);
        if (ret != Z_OK && ret != Z_STREAM_END && ret != Z_BUF_ERROR)
            return QByteArray();
        out += QByteArray::fromRawData(chunk.constData(), chunk.size() - int(stream.avail_out));
    } while (ret != Z_STREAM_END && stream.avail_in > 0);

    inflateEnd(&stream);
    return out;
}

// 从流式 ZIP 中按条目名提取压缩数据(跳过 data descriptor 定位由 EOCD/central 处理,
// 此处直接顺序扫描 local header)
QByteArray utExtractDeflatedEntry(const QByteArray &zip, const QString &name, quint16 *method = nullptr)
{
    const QByteArray nameBytes = name.toUtf8();
    const int size = zip.size();
    int pos = 0;
    while (pos + 30 <= size) {
        if (zip.mid(pos, 4) != QByteArray("PK\x03\x04", 4))
            break;
        const quint16 nameLen = quint16(uchar(zip[pos + 26])) | (quint16(uchar(zip[pos + 27])) << 8);
        const quint16 m = quint16(uchar(zip[pos + 8])) | (quint16(uchar(zip[pos + 9])) << 8);
        const quint32 dataLen = quint32(uchar(zip[pos + 18])) | (quint32(uchar(zip[pos + 19])) << 8)
                | (quint32(uchar(zip[pos + 20])) << 16) | (quint32(uchar(zip[pos + 21])) << 24);
        const QByteArray entryName = zip.mid(pos + 30, nameLen);
        const int dataPos = pos + 30 + nameLen;
        if (entryName == nameBytes) {
            if (method)
                *method = m;
            // 流式条目 local header 中大小为 0,数据长度以 central directory 为准,
            // 但对同一条目可从 data descriptor 回推——这里直接返回后续数据,
            // 由调用方按 central dir 的 compSize 截断
            return zip.mid(dataPos, size - dataPos);
        }
        // 顺序扫描:跳过本条目需要知道压缩后大小,非目标条目直接放弃扫描
        if (dataLen == 0)
            break;
        pos = dataPos + int(dataLen);
    }
    return QByteArray();
}

// 从 central directory 读取条目(compSize/method)
struct UtCentralInfo {
    quint16 method = 0;
    quint32 compSize = 0;
    quint32 size = 0;
    quint32 offset = 0;
};
UtCentralInfo utCentralEntry(const QByteArray &zip, const QString &name)
{
    UtCentralInfo info;
    const QByteArray sig("PK\x01\x02", 4);
    int pos = zip.indexOf(sig);
    if (pos < 0)
        return info;
    while (pos + 46 <= zip.size()) {
        if (zip.mid(pos, 4) != sig)
            break;
        const quint16 nameLen = quint16(uchar(zip[pos + 28])) | (quint16(uchar(zip[pos + 29])) << 8);
        const QByteArray entryName = zip.mid(pos + 46, nameLen);
        if (entryName == name.toUtf8()) {
            info.method = quint16(uchar(zip[pos + 10])) | (quint16(uchar(zip[pos + 11])) << 8);
            info.compSize = quint32(uchar(zip[pos + 20])) | (quint32(uchar(zip[pos + 21])) << 8)
                    | (quint32(uchar(zip[pos + 22])) << 16) | (quint32(uchar(zip[pos + 23])) << 24);
            info.size = quint32(uchar(zip[pos + 24])) | (quint32(uchar(zip[pos + 25])) << 8)
                    | (quint32(uchar(zip[pos + 26])) << 16) | (quint32(uchar(zip[pos + 27])) << 24);
            info.offset = quint32(uchar(zip[pos + 42])) | (quint32(uchar(zip[pos + 43])) << 8)
                    | (quint32(uchar(zip[pos + 44])) << 16) | (quint32(uchar(zip[pos + 45])) << 24);
            return info;
        }
        pos += 46 + nameLen;
    }
    return info;
}

}   // namespace

// 流式写出:条目 method=8(DEFLATE),解压后内容一致
TEST(UT_ZipStreamWriter, deflateEntry_roundTrip)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());
    const QString path = dir.filePath("all.zip");

    QByteArray payload(100000, Qt::Uninitialized);
    for (int i = 0; i < payload.size(); ++i)
        payload.data()[i] = char("abcdefghijklmnopqrstuvwxyz"[i % 26]);   // 高度可压缩

    {
        ZipStreamWriter zw;
        ASSERT_TRUE(zw.open(path));
        ASSERT_TRUE(zw.startFile("journal/journalctl.log"));
        // 分多段写入,覆盖流式增量压缩路径
        for (int off = 0; off < payload.size(); off += 7919) {
            ASSERT_TRUE(zw.write(payload.mid(off, qMin(7919, payload.size() - off))));
        }
        ASSERT_TRUE(zw.endFile());
        ASSERT_TRUE(zw.finish("test"));
    }

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();

    const UtCentralInfo info = utCentralEntry(zip, "journal/journalctl.log");
    EXPECT_EQ(info.method, 8);               // DEFLATE
    EXPECT_EQ(info.size, quint32(payload.size()));
    EXPECT_LT(info.compSize, quint32(payload.size() / 10));   // 实际被压缩

    // 从条目偏移直接取压缩数据并解压比对
    ASSERT_GE(int(info.offset) + 30, 0);
    const int nameLen = quint16(uchar(zip[int(info.offset) + 26])) | (quint16(uchar(zip[int(info.offset) + 27])) << 8);
    const QByteArray deflated = zip.mid(int(info.offset) + 30 + nameLen, int(info.compSize));
    EXPECT_EQ(utInflate(deflated), payload);
}

// 流式写出:空条目、目录条目与多条目共存,central directory 记录正确
TEST(UT_ZipStreamWriter, mixedEntries_directoryAndEmpty)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());
    const QString path = dir.filePath("mix.zip");

    {
        ZipStreamWriter zw;
        ASSERT_TRUE(zw.open(path));
        ASSERT_TRUE(zw.addDirectory("dpkg"));
        ASSERT_TRUE(zw.startFile("dpkg/dpkg.log"));
        ASSERT_TRUE(zw.write("2026-12-01 10:00:00 install libfoo\n"));
        ASSERT_TRUE(zw.endFile());
        ASSERT_TRUE(zw.startFile("empty.txt"));
        ASSERT_TRUE(zw.endFile());   // 零字节条目
        ASSERT_TRUE(zw.finish());
    }

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();

    const UtCentralInfo dirInfo = utCentralEntry(zip, "dpkg/");
    EXPECT_EQ(dirInfo.method, 0);            // 目录条目 STORE
    EXPECT_EQ(dirInfo.compSize, quint32(0));
    EXPECT_EQ(dirInfo.size, quint32(0));

    const UtCentralInfo fileInfo = utCentralEntry(zip, "dpkg/dpkg.log");
    EXPECT_EQ(fileInfo.method, 8);
    EXPECT_GT(fileInfo.compSize, quint32(0));

    const UtCentralInfo emptyInfo = utCentralEntry(zip, "empty.txt");
    EXPECT_EQ(emptyInfo.method, 8);
    EXPECT_EQ(emptyInfo.size, quint32(0));

    // EOCD 条目数 3
    const int eocdPos = zip.lastIndexOf(QByteArray("PK\x05\x06", 4));
    ASSERT_GE(eocdPos, 0);
    const quint16 count = quint16(uchar(zip[eocdPos + 10])) | (quint16(uchar(zip[eocdPos + 11])) << 8);
    EXPECT_EQ(count, 3);
}

// 状态机:未 open / 条目重叠 / finish 后不可再写
TEST(UT_ZipStreamWriter, stateMachine_rejectsInvalidOps)
{
    ZipStreamWriter zw;
    EXPECT_FALSE(zw.startFile("a"));          // 未 open
    EXPECT_FALSE(zw.write("x"));
    EXPECT_FALSE(zw.endFile());
    EXPECT_FALSE(zw.addDirectory("d"));

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());
    ASSERT_TRUE(zw.open(dir.filePath("s.zip")));
    ASSERT_TRUE(zw.startFile("a"));
    EXPECT_FALSE(zw.startFile("b"));          // 上一条目未 end
    EXPECT_FALSE(zw.addDirectory("d"));
    ASSERT_TRUE(zw.endFile());
    ASSERT_TRUE(zw.finish());
    EXPECT_FALSE(zw.write("late"));           // 已 finish
}
