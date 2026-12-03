// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef ZIPWRITER_H
#define ZIPWRITER_H

#include <QByteArray>
#include <QFile>
#include <QList>
#include <QString>

// 内部实现辅助:独立声明便于单元测试直接验证(不属于公开 API)
namespace ZipDetail {
quint32 crc32(const QByteArray &data);        // 标准 CRC-32(IEEE 802.3,多项式 0xEDB88320)
quint32 crc32Update(quint32 crc, const QByteArray &data);   // 流式增量 CRC-32
QString escapeXml(const QString &text);       // XML 1.0 转义,非法控制字符丢弃
}

/**
 * @brief ZipWriter:零三方依赖的极简 ZIP 容器写入器(OOXML 包共用)
 *
 * 仅依赖 QtCore 公开 API:
 *  - 条目采用 STORE(不压缩)方式,CRC-32 手写实现,无 zlib 依赖
 *  - XML/文本部件体积小,STORE 不压缩的体积开销可忽略
 *  - saveAs 使用 QSaveFile 原子写,失败不留半截文件
 *
 * 供 XlsxWriter / DocxWriter 共用。
 */
class ZipWriter
{
public:
    ZipWriter() = default;

    /**
     * @brief addFile:向容器添加一个条目(同名后添加者覆盖先添加者)
     * @param name:条目名(如 "word/document.xml")
     * @param data:条目内容
     */
    void addFile(const QString &name, const QByteArray &data);

    /**
     * @brief saveAs:组装 ZIP 结构(local header + central directory + EOCD)并落盘
     * @param filePath:目标文件路径
     * @return true:写出成功,false:文件无法写入
     */
    bool saveAs(const QString &filePath);

private:
    struct Entry {
        QString name;
        QByteArray data;
    };

    QList<Entry> m_entries;
};

/**
 * @brief ZipStreamWriter:流式 ZIP 写入器(适合大文件逐段写入)
 *
 * 依赖 QtCore 公开 API 与 zlib:
 *  - 直接写目标文件,不整包驻留内存(适配"导出全部日志"的大体量场景)
 *  - 每个条目使用 data descriptor(签名 PK\x07\x08)承载 CRC/大小,
 *    写入前无需预知条目大小
 *  - 文件条目 DEFLATE 压缩(与旧 minizip Z_DEFLATED 行为一致),
 *    目录条目以名称末尾 '/' 表达,内容为空(STORE)
 */
class ZipStreamWriter
{
public:
    ZipStreamWriter() = default;
    ~ZipStreamWriter();

    ZipStreamWriter(const ZipStreamWriter &) = delete;
    ZipStreamWriter &operator=(const ZipStreamWriter &) = delete;

    /**
     * @brief open:打开目标 ZIP 文件(已存在则清空)
     * @param filePath:目标文件路径
     * @return true:打开成功
     */
    bool open(const QString &filePath);

    /**
     * @brief isOpen:目标文件是否已打开
     */
    bool isOpen() const { return m_file.isOpen(); }

    /**
     * @brief startFile:开始一个文件条目(DEFLATE 压缩)
     * @param name:条目名(如 "dpkg/dpkg.log")
     * @return true:成功;未 open 或上一条目未 end 时返回 false
     */
    bool startFile(const QString &name);

    /**
     * @brief write:向当前条目写入数据段(压缩后落盘)
     * @param data:数据
     * @return true:全部写入
     */
    bool write(const QByteArray &data);

    /**
     * @brief endFile:结束当前条目(收尾压缩流、补 data descriptor 并登记 central directory)
     * @return true:成功
     */
    bool endFile();

    /**
     * @brief addDirectory:添加一个目录条目(名称自动补 '/',STORE 空内容)
     */
    bool addDirectory(const QString &name);

    /**
     * @brief finish:写 central directory 与 EOCD 并关闭文件
     * @param comment:ZIP 文件注释(可为空)
     * @return true:成功;失败时目标文件已被移除
     */
    bool finish(const QString &comment = QString());

private:
    struct CentralEntry {
        QByteArray name;
        quint32 crc = 0;
        quint32 size = 0;        // 未压缩大小
        quint32 compSize = 0;    // 压缩后大小(目录条目为 0)
        quint16 method = 0;      // 0:STORE(目录) 8:DEFLATE(文件)
        quint16 flags = 0;      // 0x0008:使用 data descriptor
        quint32 offset = 0;
    };

    static void appendLe16(QByteArray &buf, quint16 v);
    static void appendLe32(QByteArray &buf, quint32 v);
    bool writeAll(const QByteArray &data);
    bool writeCompressed(const char *data, int size, bool finish);

    QFile m_file;
    QList<CentralEntry> m_entries;
    quint32 m_currentCrc = 0;
    quint32 m_currentSize = 0;
    quint32 m_currentCompSize = 0;
    bool m_inFile = false;
    void *m_zstream = nullptr;   // z_stream(仅 cpp 内使用,void* 避免 ZLIB 头泄漏)
};

#endif   // ZIPWRITER_H
