// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

// ============================================================
// 测试对象: 零三方依赖 docx 写入器 (application/DocxWriter.cpp)
// 覆盖: addHeading/addParagraph/addTable/appendRow/cell/addText/save、
//       ZIP 结构、XML 转义、越界行为、空文档、生命周期。
// 断言模式: DocxWriter 无读回 API, 统一 save 落盘到 QTemporaryDir,
//           用 utExtractStoredEntry 提取 ZIP 条目校验 XML 内容。
// ============================================================

#include "DocxWriter.h"
#include "storedzip_read_helper.h"

#include <QByteArray>
#include <QFile>
#include <QString>
#include <QTemporaryDir>

#include <gtest/gtest.h>

// 提取落盘 docx 中的 ZIP 条目内容
static QByteArray utDocxEntryOf(DocxWriter &writer, const QTemporaryDir &dir,
                                const QString &name)
{
    const QString path = dir.filePath("ut_docx.docx");
    if (!writer.save(path))
        return QByteArray();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return QByteArray();
    return utExtractStoredEntry(f.readAll(), name);
}

// ---------- addHeading ----------
// addHeading: 默认级别为 Heading1
TEST(UT_DocxWriter, addHeading_defaultLevel1)
{
    DocxWriter writer;
    QTemporaryDir tmpDir;

    writer.addHeading("概况");
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("<w:pStyle w:val=\"Heading1\"/>"));
    EXPECT_TRUE(xml.contains("概况"));
    // pPr 必须位于 run 之前(OOXML schema 顺序)
    const int pPrPos = xml.indexOf("<w:pPr>");
    const int runPos = xml.indexOf("<w:r>");
    EXPECT_GE(pPrPos, 0);
    EXPECT_GT(runPos, pPrPos);
}

// addHeading: 级别 2 映射 Heading2
TEST(UT_DocxWriter, addHeading_level2)
{
    DocxWriter writer;
    QTemporaryDir tmpDir;

    writer.addHeading("CPU", 2);
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    EXPECT_TRUE(QString::fromUtf8(doc).contains("<w:pStyle w:val=\"Heading2\"/>"));
}

// ---------- addParagraph ----------
// addParagraph: 普通段落无 pStyle(Normal 为默认样式)
TEST(UT_DocxWriter, addParagraph_withText)
{
    DocxWriter writer;
    QTemporaryDir tmpDir;

    writer.addParagraph("设备:  UOS-PC");
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("设备:  UOS-PC"));
    EXPECT_FALSE(xml.contains("<w:pStyle"));
}

// addParagraph: 特殊字符转义
TEST(UT_DocxWriter, addParagraph_escapesXml)
{
    DocxWriter writer;
    QTemporaryDir tmpDir;

    writer.addParagraph("a<b>c&d\"e'f\t制表\n换行");
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("a&lt;b&gt;c&amp;d&quot;e&apos;f\t制表\n换行"));
}

// ---------- addTable / addRow / addColumn / appendRow ----------
// addTable: 初始行列规模正确
TEST(UT_DocxWriter, addTable_initialSize)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(2, 3);

    EXPECT_EQ(tab->rowCount(), 2);
    EXPECT_EQ(tab->columnCount(), 3);
}

// addTable: 负数行列按 0 处理
TEST(UT_DocxWriter, addTable_negativeClampsToZero)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(-1, -2);

    EXPECT_EQ(tab->rowCount(), 0);
    EXPECT_EQ(tab->columnCount(), 0);
}

// Table::addRow/addColumn: 动态扩展并保持已有内容
TEST(UT_DocxWriter, addRowColumn_grows)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 0);

    tab->addColumn();
    tab->addColumn();
    tab->cell(0, 0)->addText("制造商");
    tab->addRow();
    tab->cell(1, 1)->addText("型号");

    QTemporaryDir tmpDir;
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");
    const QString xml = QString::fromUtf8(doc);
    EXPECT_EQ(tab->rowCount(), 2);
    EXPECT_EQ(tab->columnCount(), 2);
    EXPECT_TRUE(xml.contains("制造商"));
    EXPECT_TRUE(xml.contains("型号"));
}

// appendRow: 追加一行并按序填入(本项目导出的主用法)
TEST(UT_DocxWriter, appendRow_fillsColumnsInOrder)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 4);   // 表头行

    tab->appendRow({"2026-01-01", "主机名", "daemon", "消息内容"});
    QTemporaryDir tmpDir;
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_EQ(tab->rowCount(), 2);
    EXPECT_EQ(tab->columnCount(), 4);
    EXPECT_TRUE(xml.contains("2026-01-01"));
    EXPECT_TRUE(xml.contains("主机名"));
    EXPECT_TRUE(xml.contains("daemon"));
    EXPECT_TRUE(xml.contains("消息内容"));
}

// appendRow: 超出列数的值被忽略,不足的列留空
TEST(UT_DocxWriter, appendRow_clampsToColumnCount)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 2);

    tab->appendRow({"a", "b", "c"});    // "c" 超出 2 列被忽略
    tab->appendRow({"d"});              // 第 2 列留空
    QTemporaryDir tmpDir;
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_EQ(tab->rowCount(), 3);
    EXPECT_FALSE(xml.contains(">c<"));
    EXPECT_TRUE(xml.contains("a"));
    EXPECT_TRUE(xml.contains("b"));
    EXPECT_TRUE(xml.contains("d"));
}

// appendRow: 空表格(0 列)追加行为安全
TEST(UT_DocxWriter, appendRow_emptyTableSafe)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(0, 0);

    tab->appendRow({"x"});
    EXPECT_EQ(tab->rowCount(), 1);
    EXPECT_EQ(tab->columnCount(), 0);
}

// addTable: 空表格输出空 tblGrid 且无行
TEST(UT_DocxWriter, addTable_emptyTableXml)
{
    DocxWriter writer;
    writer.addTable(0, 0);
    QTemporaryDir tmpDir;

    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("<w:tbl>"));
    EXPECT_TRUE(xml.contains("<w:tblGrid></w:tblGrid>"));
    EXPECT_FALSE(xml.contains("<w:tr>"));
}

// ---------- cell / addText ----------
// cell: 越界返回 nullptr
TEST(UT_DocxWriter, cell_outOfRange)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 1);

    EXPECT_EQ(tab->cell(1, 0), nullptr);
    EXPECT_EQ(tab->cell(0, 1), nullptr);
    EXPECT_EQ(tab->cell(-1, 0), nullptr);
    EXPECT_NE(tab->cell(0, 0), nullptr);
}

// cell: 重复取同一格返回同一指针,后写覆盖先写
TEST(UT_DocxWriter, cell_samePointerOverwrite)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 1);

    DocxCell *first = tab->cell(0, 0);
    DocxCell *second = tab->cell(0, 0);
    first->addText("旧值");
    second->addText("新值");
    QTemporaryDir tmpDir;
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    EXPECT_EQ(first, second);
    EXPECT_TRUE(QString::fromUtf8(doc).contains("新值"));
    EXPECT_FALSE(QString::fromUtf8(doc).contains("旧值"));
}

// cell: addText 转义特殊字符
TEST(UT_DocxWriter, cell_escapesXml)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 1);
    QTemporaryDir tmpDir;

    tab->cell(0, 0)->addText("<&>");
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    EXPECT_TRUE(QString::fromUtf8(doc).contains("&lt;&amp;&gt;"));
}

// ---------- save ----------
// save: 完整 ZIP 结构与 OOXML 部件齐全
TEST(UT_DocxWriter, save_zipStructure)
{
    DocxWriter writer;
    writer.addHeading("概况");
    writer.addParagraph("文本");
    DocxTable *tab = writer.addTable(1, 1);
    tab->cell(0, 0)->addText("单元格");
    QTemporaryDir tmpDir;
    QString path = tmpDir.filePath("ut_docx_full.docx");

    EXPECT_TRUE(writer.save(path));

    QFile f(path);
    ASSERT_TRUE(f.open(QIODevice::ReadOnly));
    const QByteArray zip = f.readAll();
    const char *parts[] = {
        "[Content_Types].xml", "_rels/.rels", "docProps/core.xml", "docProps/app.xml",
        "word/document.xml", "word/_rels/document.xml.rels", "word/styles.xml"
    };
    for (const char *part : parts)
        EXPECT_FALSE(utExtractStoredEntry(zip, QString::fromLatin1(part)).isEmpty()) << part;
}

// save: 表格带六向边框定义
TEST(UT_DocxWriter, save_tableBorders)
{
    DocxWriter writer;
    writer.addTable(1, 1);
    QTemporaryDir tmpDir;

    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("<w:tblBorders>"));
    EXPECT_EQ(xml.count("w:val=\"single\""), 6);
}

// save: 表格后必须跟空段落(OOXML 要求)
TEST(UT_DocxWriter, save_tableFollowedByParagraph)
{
    DocxWriter writer;
    writer.addTable(1, 1);
    QTemporaryDir tmpDir;

    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("</w:tbl><w:p/>"));
}

// save: 空文档也能生成有效包
TEST(UT_DocxWriter, save_emptyDocument)
{
    DocxWriter writer;
    QTemporaryDir tmpDir;

    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");

    const QString xml = QString::fromUtf8(doc);
    EXPECT_TRUE(xml.contains("<w:body>"));
    EXPECT_TRUE(xml.contains("<w:sectPr>"));
    EXPECT_FALSE(xml.contains("<w:pStyle"));
}

// save: 不可写路径返回 false
TEST(UT_DocxWriter, save_badPath)
{
    DocxWriter writer;

    EXPECT_FALSE(writer.save("/nonexistent-dir-ut/doc.docx"));
    EXPECT_FALSE(writer.save(QString()));
}

// ---------- styles ----------
// save: styles.xml 内置 Heading1/Heading2 样式
TEST(UT_DocxWriter, save_stylesDefined)
{
    DocxWriter writer;
    writer.addHeading("标题", 1);
    writer.addHeading("小节", 2);
    QTemporaryDir tmpDir;

    const QByteArray styles = utDocxEntryOf(writer, tmpDir, "word/styles.xml");

    const QString xml = QString::fromUtf8(styles);
    EXPECT_TRUE(xml.contains("w:styleId=\"Heading1\""));
    EXPECT_TRUE(xml.contains("w:styleId=\"Heading2\""));
    EXPECT_TRUE(xml.contains("<w:outlineLvl w:val=\"0\"/>"));
    EXPECT_TRUE(xml.contains("<w:outlineLvl w:val=\"1\"/>"));
}

// ---------- DocxWriter 生命周期 ----------
// setCellText: 越界安全返回(测试构建 -fno-access-control 可直调私有方法)
TEST(UT_DocxWriter, setCellText_outOfRangeSafe)
{
    DocxWriter writer;
    DocxTable *tab = writer.addTable(1, 1);

    tab->setCellText(5, 5, "x");
    tab->setCellText(-1, 0, "x");
    tab->setCellText(0, -1, "x");

    tab->setCellText(0, 0, "ok");
    QTemporaryDir tmpDir;
    const QByteArray doc = utDocxEntryOf(writer, tmpDir, "word/document.xml");
    EXPECT_TRUE(QString::fromUtf8(doc).contains("ok"));
}

// addTable: 表格由 DocxWriter 释放,不泄漏(ASAN 环境下泄漏会报错)
TEST(UT_DocxWriter, destructor_ownsTables)
{
    {
        DocxWriter writer;
        DocxTable *tab = writer.addTable(1, 1);
        tab->cell(0, 0)->addText("内容");
        tab->appendRow({"a", "b"});
    }

    SUCCEED();
}
