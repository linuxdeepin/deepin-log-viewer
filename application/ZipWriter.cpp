// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ZipWriter.h"

#include <QDate>
#include <QSaveFile>
#include <QTime>

#include <zlib.h>

#include <algorithm>


// ============================================================
// 内部工具:CRC-32 / XML 转义(独立成自由函数便于单测直测)
// ============================================================
namespace ZipDetail {

static const quint32 *crc32Table()
{
    static quint32 table[256];
    static bool tableReady = false;
    if (!tableReady) {
        for (quint32 i = 0; i < 256; ++i) {
            quint32 c = i;
            for (int k = 0; k < 8; ++k)
                c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        tableReady = true;
    }
    return table;
}

quint32 crc32(const QByteArray &data)
{
    return crc32Update(0xFFFFFFFFu, data) ^ 0xFFFFFFFFu;
}

quint32 crc32Update(quint32 crc, const QByteArray &data)
{
    const quint32 *table = crc32Table();
    const unsigned char *p = reinterpret_cast<const unsigned char *>(data.constData());
    for (int i = 0; i < data.size(); ++i)
        crc = table[(crc ^ p[i]) & 0xFF] ^ (crc >> 8);
    return crc;
}

QString escapeXml(const QString &text)
{
    QString out;
    out.reserve(text.size() + 8);
    for (const QChar &c : text) {
        switch (c.unicode()) {
        case u'&':  out += QLatin1String("&amp;");   break;
        case u'<':  out += QLatin1String("&lt;");    break;
        case u'>':  out += QLatin1String("&gt;");    break;
        case u'"':  out += QLatin1String("&quot;");  break;
        case u'\'': out += QLatin1String("&apos;");  break;
        default:
            // 丢弃 XML 1.0 非法控制字符(保留 \t \n \r)
            if (c.unicode() >= 0x20 || c.unicode() == 0x09 || c.unicode() == 0x0A || c.unicode() == 0x0D)
                out += c;
            break;
        }
    }
    return out;
}

}   // namespace ZipDetail

// ============================================================
// ZipWriter
// ============================================================
void ZipWriter::addFile(const QString &name, const QByteArray &data)
{
    const auto it = std::find_if(m_entries.begin(), m_entries.end(),
                                 [&name](const Entry &entry) { return entry.name == name; });
    if (it != m_entries.end()) {
        it->data = data;
        return;
    }
    m_entries.append(Entry { name, data });
}

bool ZipWriter::saveAs(const QString &filePath)
{
    if (filePath.isEmpty())
        return false;

    const int entryCount = m_entries.size();

    // 时间戳(DOS 格式)
    const QDateTime now = QDateTime::currentDateTime();
    const QTime t = now.time();
    const QDate d = now.date();
    const quint16 dosTime = quint16((t.hour() << 11) | (t.minute() << 5) | (t.second() / 2));
    const quint16 dosDate = quint16(((qMax(1980, d.year()) - 1980) << 9) | (d.month() << 5) | d.day());

    QByteArray out;
    QByteArray central;

    auto appendLe16 = [](QByteArray &buf, quint16 v) {
        buf += char(v & 0xFF);
        buf += char((v >> 8) & 0xFF);
    };
    auto appendLe32 = [](QByteArray &buf, quint32 v) {
        buf += char(v & 0xFF);
        buf += char((v >> 8) & 0xFF);
        buf += char((v >> 16) & 0xFF);
        buf += char((v >> 24) & 0xFF);
    };

    for (int i = 0; i < entryCount; ++i) {
        const QByteArray name = m_entries[i].name.toUtf8();
        const QByteArray &data = m_entries[i].data;
        const quint32 crc = ZipDetail::crc32(data);
        const quint32 offset = quint32(out.size());

        // local file header(STORE:method=0,压缩前后大小一致)
        out += QByteArray("PK\x03\x04", 4);
        appendLe16(out, 20);                  // version needed
        appendLe16(out, 0);                   // flags
        appendLe16(out, 0);                   // method: STORE
        appendLe16(out, dosTime);
        appendLe16(out, dosDate);
        appendLe32(out, crc);
        appendLe32(out, quint32(data.size()));   // compressed size
        appendLe32(out, quint32(data.size()));   // uncompressed size
        appendLe16(out, quint16(name.size()));
        appendLe16(out, 0);                   // extra len
        out += name;
        out += data;

        // central directory entry
        central += QByteArray("PK\x01\x02", 4);
        appendLe16(central, 20);              // version made by
        appendLe16(central, 20);              // version needed
        appendLe16(central, 0);               // flags
        appendLe16(central, 0);               // method: STORE
        appendLe16(central, dosTime);
        appendLe16(central, dosDate);
        appendLe32(central, crc);
        appendLe32(central, quint32(data.size()));
        appendLe32(central, quint32(data.size()));
        appendLe16(central, quint16(name.size()));
        appendLe16(central, 0);               // extra len
        appendLe16(central, 0);               // comment len
        appendLe16(central, 0);               // disk number start
        appendLe16(central, 0);               // internal attrs
        appendLe32(central, 0);               // external attrs
        appendLe32(central, offset);
        central += name;
    }

    // end of central directory
    const quint32 cdOffset = quint32(out.size());
    const quint32 cdSize = quint32(central.size());
    out += central;
    out += QByteArray("PK\x05\x06", 4);
    out += char(0); out += char(0);           // disk number
    out += char(0); out += char(0);           // disk with cd
    out += char(entryCount & 0xFF); out += char((entryCount >> 8) & 0xFF);
    out += char(entryCount & 0xFF); out += char((entryCount >> 8) & 0xFF);
    out += char(cdSize & 0xFF); out += char((cdSize >> 8) & 0xFF);
    out += char((cdSize >> 16) & 0xFF); out += char((cdSize >> 24) & 0xFF);
    out += char(cdOffset & 0xFF); out += char((cdOffset >> 8) & 0xFF);
    out += char((cdOffset >> 16) & 0xFF); out += char((cdOffset >> 24) & 0xFF);
    out += char(0); out += char(0);           // comment len

    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    if (file.write(out) != out.size()) {
        file.cancelWriting();
        return false;
    }
    return file.commit();
}

// ============================================================
// ZipStreamWriter
// ============================================================
namespace {

// DOS 时间戳
void dosTimestamp(quint16 &dosTime, quint16 &dosDate)
{
    const QDateTime now = QDateTime::currentDateTime();
    const QTime t = now.time();
    const QDate d = now.date();
    dosTime = quint16((t.hour() << 11) | (t.minute() << 5) | (t.second() / 2));
    dosDate = quint16(((qMax(1980, d.year()) - 1980) << 9) | (d.month() << 5) | d.day());
}

}   // namespace

void ZipStreamWriter::appendLe16(QByteArray &buf, quint16 v)
{
    buf += char(v & 0xFF);
    buf += char((v >> 8) & 0xFF);
}

void ZipStreamWriter::appendLe32(QByteArray &buf, quint32 v)
{
    buf += char(v & 0xFF);
    buf += char((v >> 8) & 0xFF);
    buf += char((v >> 16) & 0xFF);
    buf += char((v >> 24) & 0xFF);
}

bool ZipStreamWriter::writeAll(const QByteArray &data)
{
    return m_file.write(data) == data.size();
}

ZipStreamWriter::~ZipStreamWriter()
{
    if (m_zstream) {
        // 异常路径:startFile 后未 endFile 即析构
        auto *stream = static_cast<z_stream *>(m_zstream);
        deflateEnd(stream);
        delete stream;
        m_zstream = nullptr;
    }
    if (m_file.isOpen()) {
        // 异常路径:未正常 finish 就析构,移除残缺文件
        const QString path = m_file.fileName();
        m_file.close();
        if (!path.isEmpty())
            QFile::remove(path);
    }
}

bool ZipStreamWriter::open(const QString &filePath)
{
    if (filePath.isEmpty())
        return false;
    if (m_file.isOpen())
        return false;

    m_file.setFileName(filePath);
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    m_entries.clear();
    m_inFile = false;
    return true;
}

bool ZipStreamWriter::startFile(const QString &name)
{
    if (!m_file.isOpen() || m_inFile || name.isEmpty())
        return false;

    quint16 dosTime, dosDate;
    dosTimestamp(dosTime, dosDate);

    CentralEntry entry;
    entry.name = name.toUtf8();
    entry.offset = quint32(m_file.pos());
    entry.method = 8;                         // DEFLATE
    entry.flags = 0x0008;                     // 使用 data descriptor

    QByteArray header;
    header += QByteArray("PK\x03\x04", 4);
    appendLe16(header, 20);                  // version needed
    appendLe16(header, 0x0008);              // flags: 使用 data descriptor
    appendLe16(header, 8);                   // method: DEFLATE
    appendLe16(header, dosTime);
    appendLe16(header, dosDate);
    appendLe32(header, 0);                   // crc(在 descriptor 中给出)
    appendLe32(header, 0);                   // compressed size
    appendLe32(header, 0);                   // uncompressed size
    appendLe16(header, quint16(entry.name.size()));
    appendLe16(header, 0);                   // extra len
    header += entry.name;

    if (!writeAll(header))
        return false;

    // 压缩流:level 1(与旧 minizip Z_BEST_SPEED 一致),raw deflate(-MAX_WBITS,
    // zip 条目 deflate 不带 zlib 头尾)
    auto *stream = new z_stream {};
    if (deflateInit2(stream, 1, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) != Z_OK) {
        delete stream;
        return false;
    }
    m_zstream = stream;

    m_entries.append(entry);
    m_currentCrc = 0xFFFFFFFFu;
    m_currentSize = 0;
    m_currentCompSize = 0;
    m_inFile = true;
    return true;
}

// 压缩一段数据并落盘;finish=true 时以 Z_FINISH 收尾压缩流
bool ZipStreamWriter::writeCompressed(const char *data, int size, bool finish)
{
    auto *stream = static_cast<z_stream *>(m_zstream);
    if (size > 0) {
        stream->next_in = reinterpret_cast<Bytef *>(const_cast<char *>(data));
        stream->avail_in = static_cast<uInt>(size);
    }

    QByteArray out;
    out.resize(finish ? 4096 : 64 * 1024);
    const int flushMode = finish ? Z_FINISH : Z_NO_FLUSH;
    int ret = Z_OK;
    do {
        stream->next_out = reinterpret_cast<Bytef *>(out.data());
        stream->avail_out = static_cast<uInt>(out.size());
        ret = deflate(stream, flushMode);
        if (ret != Z_OK && ret != Z_BUF_ERROR && ret != Z_STREAM_END)
            return false;
        const int produced = out.size() - int(stream->avail_out);
        if (produced > 0) {
            if (!writeAll(QByteArray::fromRawData(out.constData(), produced)))
                return false;
            m_currentCompSize += quint32(produced);
        }
        // Z_NO_FLUSH 时 deflate 可能吞掉全部输入而未产出输出,循环条件以 avail_in 为准
    } while ((finish && ret != Z_STREAM_END) || (!finish && stream->avail_in > 0));

    return true;
}

bool ZipStreamWriter::write(const QByteArray &data)
{
    if (!m_inFile || data.isEmpty())
        return m_inFile;

    if (!writeCompressed(data.constData(), data.size(), false))
        return false;
    m_currentCrc = ZipDetail::crc32Update(m_currentCrc, data);
    m_currentSize += quint32(data.size());
    return true;
}

bool ZipStreamWriter::endFile()
{
    if (!m_inFile)
        return false;

    const bool ok = writeCompressed(nullptr, 0, true);

    auto *stream = static_cast<z_stream *>(m_zstream);
    deflateEnd(stream);
    delete stream;
    m_zstream = nullptr;

    if (!ok)
        return false;

    CentralEntry &entry = m_entries.last();
    entry.crc = m_currentCrc ^ 0xFFFFFFFFu;
    entry.size = m_currentSize;
    entry.compSize = m_currentCompSize;
    m_inFile = false;

    // data descriptor:签名 + crc + compressed size + uncompressed size
    QByteArray desc;
    desc += QByteArray("PK\x07\x08", 4);
    appendLe32(desc, entry.crc);
    appendLe32(desc, entry.compSize);
    appendLe32(desc, entry.size);
    return writeAll(desc);
}

bool ZipStreamWriter::addDirectory(const QString &name)
{
    if (!m_file.isOpen() || m_inFile || name.isEmpty())
        return false;

    quint16 dosTime, dosDate;
    dosTimestamp(dosTime, dosDate);

    QString dirName = name;
    if (!dirName.endsWith(QLatin1Char('/')))
        dirName += QLatin1Char('/');

    CentralEntry entry;
    entry.name = dirName.toUtf8();
    entry.offset = quint32(m_file.pos());

    QByteArray header;
    header += QByteArray("PK\x03\x04", 4);
    appendLe16(header, 20);                  // version needed
    appendLe16(header, 0);                   // flags
    appendLe16(header, 0);                   // method: STORE
    appendLe16(header, dosTime);
    appendLe16(header, dosDate);
    appendLe32(header, 0);                   // crc: 空内容
    appendLe32(header, 0);                   // compressed size
    appendLe32(header, 0);                   // uncompressed size
    appendLe16(header, quint16(entry.name.size()));
    appendLe16(header, 0);                   // extra len
    header += entry.name;

    if (!writeAll(header))
        return false;

    m_entries.append(entry);
    return true;
}

bool ZipStreamWriter::finish(const QString &comment)
{
    if (!m_file.isOpen() || m_inFile)
        return false;

    const QString path = m_file.fileName();
    const int entryCount = m_entries.size();

    // central directory
    QByteArray central;
    for (const CentralEntry &entry : qAsConst(m_entries)) {
        quint16 dosTime, dosDate;
        dosTimestamp(dosTime, dosDate);

        central += QByteArray("PK\x01\x02", 4);
        appendLe16(central, 20);              // version made by
        appendLe16(central, 20);              // version needed
        appendLe16(central, entry.flags);     // flags
        appendLe16(central, entry.method);     // method
        appendLe16(central, dosTime);
        appendLe16(central, dosDate);
        appendLe32(central, entry.crc);
        appendLe32(central, entry.compSize);
        appendLe32(central, entry.size);
        appendLe16(central, quint16(entry.name.size()));
        appendLe16(central, 0);               // extra len
        appendLe16(central, 0);               // comment len
        appendLe16(central, 0);               // disk number start
        appendLe16(central, 0);               // internal attrs
        appendLe32(central, 0);               // external attrs
        appendLe32(central, entry.offset);
        central += entry.name;
    }

    const quint32 cdOffset = quint32(m_file.pos());
    const quint32 cdSize = quint32(central.size());
    if (!writeAll(central))
        return false;

    const QByteArray commentBytes = comment.toUtf8();
    QByteArray eocd;
    eocd += QByteArray("PK\x05\x06", 4);
    appendLe16(eocd, 0);                      // disk number
    appendLe16(eocd, 0);                      // disk with cd
    appendLe16(eocd, quint16(entryCount));
    appendLe16(eocd, quint16(entryCount));
    appendLe32(eocd, cdSize);
    appendLe32(eocd, cdOffset);
    appendLe16(eocd, quint16(commentBytes.size()));
    eocd += commentBytes;

    if (!writeAll(eocd))
        return false;

    m_file.close();
    return true;
}
