// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

// ============================================================
// 测试对象: 零三方依赖 xlsx 写入器 (application/XlsxWriter.cpp)
// 覆盖: 列名转换、单元格写入/覆盖/越界截断、中文与 XML 转义、
//       ZIP(STORE) 结构完整性、OOXML 部件内容、动态样式、异常路径。
// 注: ZIP 内容提取使用测试专用 STORE 读取辅助(storedzip_read_helper.h)。
// ============================================================

#include "XlsxWriter.h"
#include "ZipWriter.h"
#include "storedzip_read_helper.h"

#include <QFile>
#include <QTemporaryDir>

#include <gtest/gtest.h>

// ------------------------------------------------------------
// XlsxDetail::columnName 自由函数直测
// ------------------------------------------------------------
TEST(UT_XlsxWriter, columnName_basic)
{
    EXPECT_EQ(XlsxDetail::columnName(1), QString::fromLatin1("A"));
    EXPECT_EQ(XlsxDetail::columnName(26), QString::fromLatin1("Z"));
}

TEST(UT_XlsxWriter, columnName_multiLetters)
{
    EXPECT_EQ(XlsxDetail::columnName(27), QString::fromLatin1("AA"));
    EXPECT_EQ(XlsxDetail::columnName(52), QString::fromLatin1("AZ"));
    EXPECT_EQ(XlsxDetail::columnName(703), QString::fromLatin1("AAA"));
}

TEST(UT_XlsxWriter, columnName_clampsToValid)
{
    EXPECT_EQ(XlsxDetail::columnName(0), QString::fromLatin1("A"));
    EXPECT_EQ(XlsxDetail::columnName(-5), QString::fromLatin1("A"));
}

// ------------------------------------------------------------
// XlsxWriter::write
// ------------------------------------------------------------
// write: 同格覆盖后写胜出
TEST(UT_XlsxWriter, write_overwriteSameCell_lastWins)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("first"));
    xlsx.write(1, 1, QStringLiteral("second"));

    QTemporaryDir dir;
    const QString path = dir.filePath("overwrite.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray sheet = utExtractStoredEntry(f.readAll(), "xl/worksheets/sheet1.xml");
    EXPECT_FALSE(sheet.contains("first"));
    EXPECT_TRUE(sheet.contains("second"));
}

// write: 越界行列截断到 A1
TEST(UT_XlsxWriter, write_clampsInvalidRowCol)
{
    XlsxWriter xlsx;
    xlsx.write(0, 0, QStringLiteral("clamped"));   // 截断到 1,1

    QTemporaryDir dir;
    const QString path = dir.filePath("clamp.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray sheet = utExtractStoredEntry(f.readAll(), "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("r=\"A1\""));
}

// write: 中文与特殊字符转义
TEST(UT_XlsxWriter, write_chineseAndSpecialText)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("主机<Core&I7> \"测试\""));

    QTemporaryDir dir;
    const QString path = dir.filePath("utf8.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray sheet = utExtractStoredEntry(f.readAll(), "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("主机&lt;Core&amp;I7&gt; &quot;测试&quot;"));
}

// ------------------------------------------------------------
// XlsxWriter::saveAs — 结构与内容
// ------------------------------------------------------------
class UT_XlsxWriter_Fixture : public ::testing::Test
{
public:
    void SetUp() override
    {
        dir = new QTemporaryDir;
    }
    void TearDown() override
    {
        delete dir;
    }
    QByteArray readAll(const QString &name) const
    {
        QFile f(dir->filePath(name));
        if (!f.open(QIODevice::ReadOnly))
            return QByteArray();
        return f.readAll();
    }
    QTemporaryDir *dir = nullptr;
};

// saveAs: 空写入器产出有效空表
TEST_F(UT_XlsxWriter_Fixture, saveAs_emptyWriter_producesValidEmptySheet)
{
    XlsxWriter xlsx;
    const QString path = dir->filePath("empty.xlsx");
    EXPECT_TRUE(xlsx.saveAs(path));

    const QByteArray zip = readAll("empty.xlsx");
    EXPECT_TRUE(zip.startsWith(QByteArray("PK\x03\x04", 4)));
    const QByteArray sheet = utExtractStoredEntry(zip, "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("<sheetData/>"));
}

// saveAs: 7 个 OOXML 部件齐全
TEST_F(UT_XlsxWriter_Fixture, saveAs_containsAllOoxmlParts)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("data"));
    const QString path = dir->filePath("parts.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));

    const QByteArray zip = readAll("parts.xlsx");
    EXPECT_FALSE(utExtractStoredEntry(zip, "[Content_Types].xml").isEmpty());
    EXPECT_FALSE(utExtractStoredEntry(zip, "_rels/.rels").isEmpty());
    EXPECT_FALSE(utExtractStoredEntry(zip, "docProps/app.xml").isEmpty());
    EXPECT_FALSE(utExtractStoredEntry(zip, "xl/workbook.xml").isEmpty());
    EXPECT_FALSE(utExtractStoredEntry(zip, "xl/_rels/workbook.xml.rels").isEmpty());
    EXPECT_FALSE(utExtractStoredEntry(zip, "xl/styles.xml").isEmpty());
    const QByteArray sheet = utExtractStoredEntry(zip, "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("t=\"inlineStr\""));
    EXPECT_TRUE(sheet.contains(QString("data").toUtf8()));
}

// saveAs: 行列号转换单元格引用(第 27 列 = AA)
TEST_F(UT_XlsxWriter_Fixture, saveAs_rowColToCellReference)
{
    XlsxWriter xlsx;
    xlsx.write(2, 27, QStringLiteral("AA2"));

    const QString path = dir->filePath("ref.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    const QByteArray sheet = utExtractStoredEntry(readAll("ref.xlsx"), "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("r=\"AA2\""));
    EXPECT_TRUE(sheet.contains("<row r=\"2\">"));
}

// saveAs: 默认格式单元格无样式索引
TEST_F(UT_XlsxWriter_Fixture, saveAs_defaultFormat_hasNoStyleIndex)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("plain"));

    const QString path = dir->filePath("plain.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    const QByteArray sheet = utExtractStoredEntry(readAll("plain.xlsx"), "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("<c r=\"A1\" t=\"inlineStr\">"));
}

// saveAs: 动态样式(加粗表头)生成 styles 与 s 索引
TEST_F(UT_XlsxWriter_Fixture, saveAs_boldHeaderStyle)
{
    XlsxWriter xlsx;
    XlsxFormat bold;
    bold.setFontBold(true);

    xlsx.write(1, 1, QStringLiteral("等级"), bold);      // 表头
    xlsx.write(2, 1, QStringLiteral("调试"));            // 数据行默认格式

    const QString path = dir->filePath("styles.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    const QByteArray zip = readAll("styles.xlsx");

    const QByteArray styles = utExtractStoredEntry(zip, "xl/styles.xml");
    EXPECT_TRUE(styles.contains("<b/>"));
    EXPECT_TRUE(styles.contains("<fonts count=\"2\">"));   // 默认 + 加粗
    EXPECT_TRUE(styles.contains("<cellXfs count=\"2\">"));

    const QByteArray sheet = utExtractStoredEntry(zip, "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("s=\"1\""));
}

// saveAs: dimension 覆盖最大行列
TEST_F(UT_XlsxWriter_Fixture, saveAs_dimensionRef)
{
    XlsxWriter xlsx;
    xlsx.write(1, 3, QStringLiteral("a"));
    xlsx.write(5, 1, QStringLiteral("b"));

    const QString path = dir->filePath("dim.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));
    const QByteArray sheet = utExtractStoredEntry(readAll("dim.xlsx"), "xl/worksheets/sheet1.xml");
    EXPECT_TRUE(sheet.contains("<dimension ref=\"A1:C5\"/>"));
}

// saveAs: 空路径与不存在目录返回 false
TEST_F(UT_XlsxWriter_Fixture, saveAs_invalidPaths_fails)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("x"));
    EXPECT_FALSE(xlsx.saveAs(QString()));
    EXPECT_FALSE(xlsx.saveAs(dir->filePath("no_such_dir/a/b.xlsx")));
}

// saveAs: EOCD 条目总数为 7,central directory 偏移一致
TEST_F(UT_XlsxWriter_Fixture, saveAs_zipStructure_eocdConsistent)
{
    XlsxWriter xlsx;
    xlsx.write(1, 1, QStringLiteral("a"));
    const QString path = dir->filePath("struct.xlsx");
    ASSERT_TRUE(xlsx.saveAs(path));

    const QByteArray zip = readAll("struct.xlsx");
    ASSERT_GT(zip.size(), 22);
    const int eocd = zip.size() - 22;
    EXPECT_EQ(zip.mid(eocd, 4), QByteArray("PK\x05\x06", 4));
    const quint16 entries = quint16(uchar(zip[eocd + 10])) | (quint16(uchar(zip[eocd + 11])) << 8);
    EXPECT_EQ(entries, 7);
    const quint32 cdOffset = quint32(uchar(zip[eocd + 16])) | (quint32(uchar(zip[eocd + 17])) << 8)
            | (quint32(uchar(zip[eocd + 18])) << 16) | (quint32(uchar(zip[eocd + 19])) << 24);
    EXPECT_EQ(zip.mid(int(cdOffset), 4), QByteArray("PK\x01\x02", 4));
}
