// SPDX-FileCopyrightText: 2019 - 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ut_displaycontent.h"
#include "../application/displaycontent.h"
#include "../application/exportprogressdlg.h"
#include "../application/utils.h"
#include "../logbackend.h"
#include "../application/logexportthread.h"
#include "ut_stuballthread.h"
#include "../application/DebugTimeManager.h"
#include "../application/logtreeview.h"
#include "ut_stubpublic.h"

#include <stub.h>

#include <DApplication>

#include <QDebug>
#include <QFileDialog>
#include <QPaintEvent>
#include <QDBusAbstractInterfaceBase>
#include <QStandardPaths>
#include <QMenu>
#include <QAction>
#include <QScrollBar>
#include <QTest>

class DisplayContentlx_UT : public testing::Test
{
public:
    void SetUp() //TEST跑之前会执行SetUp
    {
        m_content = new DisplayContent;
        qDebug() << "SetUp" << ENDL;
    }
    void TearDown() //TEST跑完之后会执行TearDown
    {
        delete m_content;
    }
    DisplayContent *m_content;
};

QString stub_writableLocation(QStandardPaths::StandardLocation type)
{
    Q_UNUSED(type);
    return "test";
}

QString stub_getSaveDocFileName(QWidget *parent = nullptr,
                                const QString &caption = QString(),
                                const QString &dir = QString(),
                                const QString &filter = QString(),
                                QString *selectedFilter = nullptr,
                                QFileDialog::Options options = QFileDialog::Options())
{
    Q_UNUSED(parent);
    Q_UNUSED(caption);
    Q_UNUSED(dir);
    Q_UNUSED(filter);
    Q_UNUSED(selectedFilter);
    Q_UNUSED(options);
    return "/home/Desktop/test.doc";
}

QString stub_getSaveTxtFileName(QWidget *parent = nullptr,
                                const QString &caption = QString(),
                                const QString &dir = QString(),
                                const QString &filter = QString(),
                                QString *selectedFilter = nullptr,
                                QFileDialog::Options options = QFileDialog::Options())
{
    Q_UNUSED(parent);
    Q_UNUSED(caption);
    Q_UNUSED(dir);
    Q_UNUSED(filter);
    Q_UNUSED(selectedFilter);
    Q_UNUSED(options);
    return "/home/Desktop/test.txt";
}

QString stub_getSaveXlsFileName(QWidget *parent = nullptr,
                                const QString &caption = QString(),
                                const QString &dir = QString(),
                                const QString &filter = QString(),
                                QString *selectedFilter = nullptr,
                                QFileDialog::Options options = QFileDialog::Options())
{
    Q_UNUSED(parent);
    Q_UNUSED(caption);
    Q_UNUSED(dir);
    Q_UNUSED(filter);
    Q_UNUSED(selectedFilter);
    Q_UNUSED(options);
    return "/home/Desktop/test.xls";
}

QString stub_getSaveHtmlFileName(QWidget *parent = nullptr,
                                 const QString &caption = QString(),
                                 const QString &dir = QString(),
                                 const QString &filter = QString(),
                                 QString *selectedFilter = nullptr,
                                 QFileDialog::Options options = QFileDialog::Options())
{
    Q_UNUSED(parent);
    Q_UNUSED(caption);
    Q_UNUSED(dir);
    Q_UNUSED(filter);
    Q_UNUSED(selectedFilter);
    Q_UNUSED(options);
    return "/home/Desktop/test.html";
}

int stub_singleRowHeight()
{
    return 1;
}

void stub_start(QRunnable *runnable, int priority = 0)
{
    Q_UNUSED(runnable);
    Q_UNUSED(priority);
}

void parseDnfNull(DNF_FILTERS iDnfFilter)
{
    Q_UNUSED(iDnfFilter);
}

void parseDmesgNull(DMESG_FILTERS iDmesgFilter)
{
    Q_UNUSED(iDmesgFilter);
}

void generateAppFileNull(QString path, int id, int lId, const QString &iSearchStr)
{
    Q_UNUSED(path);
    Q_UNUSED(id);
    Q_UNUSED(lId);
    Q_UNUSED(iSearchStr);
}

qint64 stub_msecsTo(const QDateTime &){
    return  200;
}

void stub_generateDnfFile(BUTTONID iDate, DNFPRIORITY iLevel){
    Q_UNUSED(iDate);
    Q_UNUSED(iLevel);
}

QString stub_getReplaceColorStr_bootwork(const char *d)
{
    return "testaaaa";
}

void stub_jounalWorkRun(){

}

bool stub_isFileExist(const QString &filePath)
{
    Q_UNUSED(filePath);
    return true;
}

bool stub_isFileExist_false(const QString &filePath)
{
    Q_UNUSED(filePath);
    return false;
}

bool stub_isCoredumpctlExist()
{
    return true;
}

bool stub_isCoredumpctlExist_false()
{
    return false;
}

int LogFileParser_parseByAudit(const AUDIT_FILTERS &)
{
    return 0;
}

int LogFileParser_parseByAuth(const AUTH_FILTERS &)
{
    return 0;
}

int LogFileParser_parseByCoredump(const COREDUMP_FILTERS &, bool)
{
    return 0;
}

void stub_refreshAuthLogList()
{
}

bool stub_showFileItem(const QString &path, const QString &startupId)
{
    Q_UNUSED(path);
    Q_UNUSED(startupId);
    return true;
}

void stub_generateOOCFile(const QString &path)
{
    Q_UNUSED(path);
}

AppLogConfig stub_appLogConfig(const QString &app)
{
    Q_UNUSED(app);
    AppLogConfig config;
    return config;
}

QList<LOG_MSG_AUDIT> stub_filterAudit(AUDIT_FILTERS filter, QList<LOG_MSG_AUDIT> list)
{
    Q_UNUSED(filter);
    return list;
}

QList<LOG_FILE_OTHERORCUSTOM> stub_filterOOC(QString str, QList<LOG_FILE_OTHERORCUSTOM> list)
{
    Q_UNUSED(str);
    return list;
}


int stub_loadSegementPage_return0(bool bBool1, bool bBool2)
{
    Q_UNUSED(bBool1);
    Q_UNUSED(bBool2);
    return 0;
}

int stub_loadSegementPage_return_neg1(bool bBool1, bool bBool2)
{
    Q_UNUSED(bBool1);
    Q_UNUSED(bBool2);
    return -1;
}

int stub_scrollBarMaximum()
{
    return 0;
}

int stub_scrollBarMaximum_nonzero()
{
    return 100;
}

int stub_scrollBarValue()
{
    return 0;
}

int stub_modelRowCount()
{
    return 0;
}

int stub_modelRowCount_large()
{
    return 600;
}

TEST_F(DisplayContentlx_UT, exportClicked_UT)
{
    Stub stub;
    m_content->selectFilter = "TEXT (*.txt)";
    stub.set(ADDR(QStandardPaths, writableLocation), stub_writableLocation);
    stub.set(ADDR(QFileDialog, getSaveFileName), stub_getSaveTxtFileName);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), stub_start);
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    m_content->m_flag = LOG_FLAG::BOOT;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::APP;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::KERN;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::JOURNAL;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::XORG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::DPKG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Normal;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Kwin;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::NONE;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->slot_exportClicked();
    EXPECT_EQ(m_content->selectFilter, "TEXT (*.txt)")<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content, nullptr)<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content->m_exportDlg, nullptr)<<"check the status after slot_exportClicked()";


}

TEST_F(DisplayContentlx_UT, exportClicked_UT001)
{
    Stub stub;
    m_content->selectFilter = "Html (*.html)";
    stub.set(ADDR(QStandardPaths, writableLocation), stub_writableLocation);
    stub.set(ADDR(QFileDialog, getSaveFileName), stub_getSaveHtmlFileName);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), stub_start);
    m_content->m_flag = LOG_FLAG::BOOT;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::APP;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::KERN;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::JOURNAL;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::XORG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::DPKG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Normal;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Kwin;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::NONE;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->slot_exportClicked();
    EXPECT_EQ(m_content->selectFilter, "Html (*.html)")<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content, nullptr)<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content->m_exportDlg, nullptr)<<"check the status after slot_exportClicked()";
}

TEST_F(DisplayContentlx_UT, exportClicked_UT002)
{
    Stub stub;
    m_content->selectFilter = "Doc (*.doc)";
    stub.set(ADDR(QStandardPaths, writableLocation), stub_writableLocation);
    stub.set(ADDR(QFileDialog, getSaveFileName), stub_getSaveDocFileName);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), stub_start);
    m_content->m_flag = LOG_FLAG::BOOT;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::APP;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::KERN;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::JOURNAL;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::XORG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::DPKG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Normal;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Kwin;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::NONE;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->slot_exportClicked();
    EXPECT_EQ(m_content->selectFilter, "Doc (*.doc)")<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content, nullptr)<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content->m_exportDlg, nullptr)<<"check the status after slot_exportClicked()";
}

TEST_F(DisplayContentlx_UT, exportClicked_UT003)
{
    Stub stub;
    m_content->selectFilter = "Xls (*.xls)";
    stub.set(ADDR(QStandardPaths, writableLocation), stub_writableLocation);
    stub.set(ADDR(QFileDialog, getSaveFileName), stub_getSaveXlsFileName);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), stub_start);
    m_content->m_flag = LOG_FLAG::BOOT;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::APP;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::KERN;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::JOURNAL;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::XORG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::DPKG;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Normal;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Kwin;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::NONE;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->slot_exportClicked();
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->slot_exportClicked();
    EXPECT_EQ(m_content->selectFilter, "Xls (*.xls)")<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content, nullptr)<<"check the status after slot_exportClicked()";
    EXPECT_NE(m_content->m_exportDlg, nullptr)<<"check the status after slot_exportClicked()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::JOURNAL;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::JOURNAL)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT002)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::BOOT;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::BOOT)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT003)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::BOOT_KLU;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::BOOT_KLU)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT005)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::APP;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::APP)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT006)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::XORG;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::XORG)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT007)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::KERN;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::KERN)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, DmesgScrollValueChanged_UT)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::Dmesg;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dmesg)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, DnfScrollValueChanged_UT)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::Dnf;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dnf)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, NormalScrollValueChanged_UT)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::Normal;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Normal)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, KwinScrollValueChanged_UT)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::Kwin;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Kwin)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, ScrollValueChanged_UT008)
{
    Stub stub;
    m_content->m_flag = LOG_FLAG::DPKG;
    stub.set(ADDR(LogTreeView, singleRowHeight), stub_singleRowHeight);
    m_content->m_treeView->verticalScrollBar()->setMaximum(1000);
    m_content->slot_vScrollValueChanged(275);
    EXPECT_NE(m_content->m_treeView,nullptr)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_treeViewLastScrollValue, 275)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_limitTag, 1)<<"check the status after slot_vScrollValueChanged()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::DPKG)<<"check the status after slot_vScrollValueChanged()";
}

TEST_F(DisplayContentlx_UT, FileParse_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    QList<LOG_MSG_DNF> list;
    QStandardItemModel m_model;
    p->parseListToModel(list, &m_model);
    QList<LOG_MSG_DMESG> m_list;
    p->parseListToModel(m_list, &m_model);
    QList<LOG_MSG_BOOT> m_list1;
    p->parseListToModel(m_list, &m_model);
    EXPECT_NE(p, nullptr);
    EXPECT_NE(p->m_transDict.count(),0)<<"check the status after parseListToModel()";
    EXPECT_NE(p->m_iconPrefix.count(),0)<<"check the status after parseListToModel()";
    EXPECT_NE(p->m_dnfIconNameMap.count(),0)<<"check the status after parseListToModel()";
    p->deleteLater();
}

TEST_F(DisplayContentlx_UT, generateDnfFile_UT)
{
    Stub stub;
    stub.set(ADDR(LogFileParser, parseByDnf), parseDnfNull);
    m_content->generateDnfFile(BUTTONID::ALL, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::ONE_DAY, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::THREE_DAYS, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::ONE_WEEK, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::ONE_MONTH, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::THREE_MONTHS, DNFPRIORITY::DEBUG);
    m_content->generateDnfFile(BUTTONID::INVALID, DNFPRIORITY::DEBUG);
    EXPECT_NE(m_content, nullptr);
}


TEST_F(DisplayContentlx_UT, generateJournalFile_UT)
{
    Stub stub;
    stub.set(ADDR(LogFileParser, parseByDnf), parseDnfNull);
    stub.set(ADDR(QDateTime,msecsTo),stub_msecsTo);
    m_content->m_journalFilter.timeFilter=0;
    m_content->m_journalFilter.eventTypeFilter=0;
    m_content->generateJournalFile(0,0,"" );
    EXPECT_NE(strlen(m_content->m_lastJournalGetTime.toString().toLatin1()),0)<<"check the status after generateJournalFile()";
    EXPECT_EQ(m_content->m_journalFilter.timeFilter, 0)<<"check the status after generateJournalFile()";
    EXPECT_EQ(m_content->m_journalFilter.eventTypeFilter, 0)<<"check the status after generateJournalFile()";
}

TEST_F(DisplayContentlx_UT, createDnfTable_UT)
{
    QList<LOG_MSG_DNF> dnfList;
    LOG_MSG_DNF dnfLog = {"2021-05-21", "DEBUG", "DNF version: 4.2.23"};
    dnfList.push_back(dnfLog);
    m_content->createDnfTable(dnfList);
    EXPECT_EQ(m_content->m_limitTag, 0)<<"check the status after createDnfTable()";
    EXPECT_NE(m_content->m_pModel, nullptr)<<"check the status after createDnfTable()";
}

TEST_F(DisplayContentlx_UT, generateDmesgFile_UT)
{
    Stub stub;
    stub.set(ADDR(LogFileParser, parseByDmesg), parseDmesgNull);
    m_content->generateDmesgFile(BUTTONID::ALL, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::ONE_DAY, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::THREE_DAYS, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::ONE_WEEK, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::ONE_MONTH, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::THREE_MONTHS, PRIORITY::ERR);
    m_content->generateDmesgFile(BUTTONID::INVALID, PRIORITY::ERR);
    EXPECT_NE(m_content, nullptr);
}

TEST_F(DisplayContentlx_UT, createDmesgTable_UT)
{
    QList<LOG_MSG_DMESG> dmesgList;
    LOG_MSG_DMESG dmesgLog = {"ERR", "2021-05-21", "DNF version: 4.2.23"};
    dmesgList.push_back(dmesgLog);
    m_content->createDmesgTable(dmesgList);
    EXPECT_EQ(m_content->m_limitTag, 0)<<"check the status after createDmesgTable()";
    EXPECT_NE(m_content->m_pModel, nullptr)<<"check the status after createDmesgTable()";
}

TEST_F(DisplayContentlx_UT, createDnfForm_UT)
{
    m_content->createDnfForm();
    EXPECT_NE(m_content->m_pModel, nullptr)<<"check the status after createDnfForm()";
    EXPECT_EQ(m_content->m_pModel->rowCount(), 0)<<"check the status after createDnfForm()";
}

TEST_F(DisplayContentlx_UT, insertDmesgTable_UT)
{
    QList<LOG_MSG_DMESG> dmesgList;
    LOG_MSG_DMESG dmesgLog = {"ERR", "2021-05-21", "DNF version: 4.2.23"};
    dmesgList.push_back(dmesgLog);
    m_content->insertDmesgTable(dmesgList, -1, -1);
    EXPECT_NE(m_content, nullptr);
}

TEST_F(DisplayContentlx_UT, insertDnfTable_UT)
{
    QList<LOG_MSG_DNF> dnfList;
    LOG_MSG_DNF dnfLog = {"2021-05-21", "DEBUG", "DNF version: 4.2.23"};
    dnfList.push_back(dnfLog);
    m_content->insertDnfTable(dnfList, -1, -1);
    EXPECT_NE(m_content, nullptr);
}

TEST_F(DisplayContentlx_UT, slot_tableItemClicked_UT)
{
    m_content->slot_tableItemClicked(QModelIndex());
    EXPECT_NE(m_content, nullptr);
    EXPECT_EQ(m_content->m_pModel->rowCount(), 0)<<"check the status after slot_tableItemClicked()";
}

TEST_F(DisplayContentlx_UT, slot_appLogs_UT)
{
    Stub stub;
    stub.set(ADDR(DisplayContent, generateAppFile), generateAppFileNull);
    m_content->slot_appLogs(1, "deepin-log-viewer");
    EXPECT_NE(m_content, nullptr);
    EXPECT_EQ(m_content->m_pLogBackend->appList.size(), 0)<<"check the status after slot_appLogs()";
    EXPECT_EQ(m_content->m_curBtnId, 1)<<"check the status after slot_appLogs()";
    EXPECT_EQ(m_content->m_curApp,"deepin-log-viewer")<<"check the status after slot_appLogs()";
}

TEST_F(DisplayContentlx_UT, slot_dpkgData_UT)
{
    QList<LOG_MSG_DPKG> dpkgList;
    LOG_MSG_DPKG dpkgLog = {"2021-05-21", "DEBUG", "DNF version: 4.2.23"};
    dpkgList.push_back(dpkgLog);
    m_content->m_flag = LOG_FLAG::DPKG;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->dListOrigin = dpkgList;
    m_content->slot_dpkgData(dpkgList);
    EXPECT_NE(m_content->m_pLogBackend->dListOrigin.size(), 0)<<"check the status after slot_dpkgData()";
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::DPKG)<<"check the status after slot_dpkgData()";
}

TEST_F(DisplayContentlx_UT, slot_XorgFinished_UT)
{
    m_content->m_flag = LOG_FLAG::XORG;
    m_content->m_firstLoadPageData = true;
    m_content->slot_XorgFinished();
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::XORG)<<"check the status after slot_XorgFinished()";
    EXPECT_EQ(m_content->m_isDataLoadComplete, true)<<"check the status after slot_XorgFinished()";
}

TEST_F(DisplayContentlx_UT, slot_kernData_UT)
{
    QList<LOG_MSG_JOURNAL> kernList;
    LOG_MSG_JOURNAL kernLog = {"2021-05-21", "UOS", "dde-daemon", "1122", "DEBUG", "DNF version: 4.2.23"};
    kernList.push_back(kernLog);
    m_content->m_flag = LOG_FLAG::KERN;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->kListOrigin = kernList;
    m_content->slot_kernData(kernList);
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::KERN)<<"check the status after slot_kernData()";
    EXPECT_NE(m_content->m_pLogBackend->kListOrigin.size(),0)<<"check the status after slot_kernData()";
}

TEST_F(DisplayContentlx_UT, slot_kwinData_UT)
{
    QList<LOG_MSG_KWIN> kwinList;
    LOG_MSG_KWIN kwinLog = {"DNF version: 4.2.23"};
    kwinList.push_back(kwinLog);
    m_content->m_flag = LOG_FLAG::Kwin;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->m_kwinList = kwinList;
    m_content->slot_kwinData(kwinList);
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Kwin)<<"check the status after slot_kwinData()";
    EXPECT_NE(m_content->m_pLogBackend->m_kwinList.size(),0)<<"check the status after slot_kwinData()";
}

TEST_F(DisplayContentlx_UT, slot_bootData_UT)
{
    QList<LOG_MSG_BOOT> bootList;
    LOG_MSG_BOOT bootLog = {"ok", "DNF version: 4.2.23"};
    bootList.push_back(bootLog);
    m_content->m_flag = LOG_FLAG::BOOT;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->bList = bootList;
    m_content->slot_bootData(bootList);
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::BOOT)<<"check the status after slot_bootData()";
    EXPECT_NE(m_content->m_pLogBackend->bList.size(), 0)<<"check the status after slot_bootData()";
}

TEST_F(DisplayContentlx_UT, slot_journalFinished_UT)
{
    m_content->m_flag = LOG_FLAG::JOURNAL;
    m_content->m_firstLoadPageData = true;
    m_content->slot_journalFinished();
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::JOURNAL)<<"check the status after slot_journalFinished()";
    EXPECT_EQ(m_content->m_isDataLoadComplete, true)<<"check the status after slot_journalFinished()";
}

TEST_F(DisplayContentlx_UT, slot_dnfFinished_UT)
{
    QList<LOG_MSG_DNF> dnfList;
    LOG_MSG_DNF dnfLog = {"ok", "DEBUG", "DNF version: 4.2.23"};
    dnfList.push_back(dnfLog);
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->dnfList = dnfList;
    m_content->slot_dnfFinished(dnfList);
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dnf)<<"check the status after slot_dnfFinished()";
    EXPECT_EQ(m_content->m_pLogBackend->dnfList.size(), 1)<<"check the status after slot_dnfFinished()";
}

TEST_F(DisplayContentlx_UT, slot_dmesgFinished_UT)
{
    QList<LOG_MSG_DMESG> dmesgList;
    LOG_MSG_DMESG dmesgLog = {"DEBUG", "ok", "DNF version: 4.2.23"};
    dmesgList.push_back(dmesgLog);
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->m_firstLoadPageData = true;
    m_content->m_pLogBackend->dmesgList = dmesgList;
    m_content->slot_dmesgFinished(dmesgList);
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dmesg)<<"check the status after slot_dmesgFinished()";
    EXPECT_EQ(m_content->m_pLogBackend->dmesgList.size(), 1)<<"check the status after slot_dmesgFinished()";
}

TEST_F(DisplayContentlx_UT, slot_normalFinished_UT)
{
    m_content->m_flag = LOG_FLAG::Normal;
    m_content->m_firstLoadPageData = true;
    m_content->slot_normalFinished();
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Normal)<<"check the status after slot_normalFinished()";
    EXPECT_EQ(m_content->m_pLogBackend->nortempList.size(), 0)<<"check the status after slot_normalFinished()";
}

TEST_F(DisplayContentlx_UT, slot_searchResult_UT)
{
    m_content->m_flag = LOG_FLAG::Dmesg;
    m_content->slot_searchResult("test");
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dmesg)<<"check the status after  slot_searchResult()";
    m_content->m_flag = LOG_FLAG::Dnf;
    m_content->slot_searchResult("test");
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::Dnf)<<"check the status after  slot_searchResult()";
    m_content->m_flag = LOG_FLAG::NONE;
    m_content->slot_searchResult("test");
    EXPECT_EQ(m_content->m_flag, LOG_FLAG::NONE)<<"check the status after  slot_searchResult()";
    EXPECT_EQ(m_content->m_pLogBackend->m_currentSearchStr, "test")<<"check the status after  slot_searchResult()";
}

TEST_F(DisplayContentlx_UT, slot_BtnSelected_UT)
{
    Stub stub;
    stub.set(ADDR(DisplayContent, generateDnfFile), stub_generateDnfFile);
    stub.set(ADDR(DisplayContent, generateDmesgFile), stub_generateDnfFile);
    QStandardItemModel *model=new QStandardItemModel;
    QStandardItem *item=new QStandardItem;
    model->appendRow(item);
    model->appendRow(item);
    model->setData(model->index(0,0),"/var/log/dnf.log",Qt::UserRole + 66);
    model->setData(model->index(1,0),"dmesg",Qt::UserRole + 66);
    m_content->slot_BtnSelected(0,0,model->index(0,0));
    m_content->slot_BtnSelected(0,0,model->index(1,0));
    EXPECT_EQ(m_content->m_curLevel, 0)<<"check the status after  slot_BtnSelected()";
    EXPECT_EQ(m_content-> m_curBtnId, 0)<<"check the status after  slot_BtnSelected()";
    delete  item;
    delete  model;
}

TEST_F(DisplayContentlx_UT, slot_logCatelogueClicked_UT){
    Stub stub;
    stub.set(ADDR(DisplayContent, generateDnfFile), stub_generateDnfFile);
    stub.set(ADDR(DisplayContent, generateDmesgFile), stub_generateDnfFile);
    QStandardItemModel *model=new QStandardItemModel;
    QStandardItem *item=new QStandardItem;
    model->appendRow(item);
    model->appendRow(item);
    model->setData(model->index(0,0),"/var/log/dnf.log",Qt::UserRole + 66);
    model->setData(model->index(1,0),"dmesg",Qt::UserRole + 66);
    m_content->slot_logCatelogueClicked(model->index(0,0));
    m_content->slot_logCatelogueClicked(model->index(1,0));
    EXPECT_EQ(m_content->m_curListIdx,model->index(1,0))<<"check the status after  slot_logCatelogueClicked()";
    m_content->m_curListIdx=model->index(0,0);
    m_content->m_flag=LOG_FLAG::Dmesg;
    m_content->slot_logCatelogueClicked(model->index(0,0));
    EXPECT_EQ(m_content->m_curListIdx,model->index(0,0))<<"check the status after  slot_logCatelogueClicked()";
    delete  item;
    delete  model;
}

TEST_F(DisplayContentlx_UT, slot_xorgData_UT){
    LOG_MSG_XORG xorg={"20210202","test"};
    QList<LOG_MSG_XORG>listXorg;
    listXorg.append(xorg);
    m_content->slot_xorgData(listXorg);
    m_content->m_flag=LOG_FLAG::XORG;
    m_content->m_pLogBackend->m_xorgCurrentIndex=1;
    m_content->m_firstLoadPageData=true;
    m_content->m_pLogBackend->xListOrigin = listXorg;
    m_content->slot_xorgData(listXorg);
    EXPECT_EQ(m_content->m_flag,LOG_FLAG::XORG)<<"check the status after  slot_xorgData()";
    EXPECT_NE(m_content->m_pLogBackend->xListOrigin.size(), 0)<<"check the status after  slot_xorgData()";
}

TEST_F(DisplayContentlx_UT, slot_journalBootFinished_UT){
    m_content->m_flag=LOG_FLAG::JOURNAL;
    m_content->m_pLogBackend->m_journalCurrentIndex=1;
    m_content->slot_journalFinished();
    EXPECT_EQ(m_content->m_flag,LOG_FLAG::JOURNAL)<<"check the status after  slot_journalBootFinished()";
    EXPECT_EQ(m_content->m_isDataLoadComplete, true)<<"check the status after  slot_journalBootFinished()";
}



TEST_F(DisplayContentlx_UT, slot_applicationData_UT){
    LOG_MSG_APPLICATOIN app={"20210202","waring","test","test","test"};
    QList<LOG_MSG_APPLICATOIN>listApp;
    listApp.append(app);
    m_content->m_flag=LOG_FLAG::APP;
    m_content->m_pLogBackend->m_appCurrentIndex=1;
    m_content->m_firstLoadPageData=true;
    m_content->m_pLogBackend->appListOrigin = listApp;
    m_content->slot_applicationData(listApp);
    EXPECT_EQ(m_content->m_flag,LOG_FLAG::APP)<<"check the status after slot_applicationData()";
    EXPECT_NE(m_content->m_pLogBackend->appListOrigin.size(),0)<<"check the status after slot_applicationData()";
}

TEST_F(DisplayContentlx_UT, slot_logLoadFailed_UT){
    m_content->slot_logLoadFailed("error");
    EXPECT_NE(m_content,nullptr)<<"check the status after slot_logLoadFailed()";
}

TEST_F(DisplayContentlx_UT, filterNomal_UT){
    NORMAL_FILTERS fiter;
    LOG_MSG_NORMAL normal={"20210202","waring","test","test"};
    QList<LOG_MSG_NORMAL>listNormal;
    listNormal.append(normal);
    LogBackend::filterNomal(fiter,listNormal);
    fiter.eventTypeFilter=1;
    LogBackend::filterNomal(fiter,listNormal);
    fiter.eventTypeFilter=2;
    LogBackend::filterNomal(fiter,listNormal);
    fiter.eventTypeFilter=3;
    LogBackend::filterNomal(fiter,listNormal);
    EXPECT_NE(m_content,nullptr)<<"check the status after filterNomal()";
}

TEST_F(DisplayContentlx_UT, slot_refreshClicked_UT){

    Stub stub;
    stub.set(ADDR(DisplayContent, generateDnfFile), stub_generateDnfFile);
    stub.set(ADDR(DisplayContent, generateDmesgFile), stub_generateDnfFile);
    QStandardItemModel *model=new QStandardItemModel;
    QStandardItem *item=new QStandardItem;
    model->appendRow(item);
    model->appendRow(item);
    model->setData(model->index(0,0),"/var/log/dnf.log",Qt::UserRole + 66);
    model->setData(model->index(1,0),"dmesg",Qt::UserRole + 66);
    m_content->slot_refreshClicked(model->index(0,0));
    m_content->slot_refreshClicked(model->index(1,0));
    m_content->m_curListIdx=model->index(0,0);
    m_content->m_flag=LOG_FLAG::Dmesg;
    m_content->slot_refreshClicked(model->index(0,0));
    EXPECT_EQ(m_content->m_curListIdx,model->index(0,0))<<"check the status after slot_refreshClicked()";
    delete  item;
    delete  model;
}

TEST_F(DisplayContentlx_UT, filterJournal_UT){

    NORMAL_FILTERS fiter;
    LOG_MSG_JOURNAL journal={"20210202","waring","test","test","test","test"};
    QList<LOG_MSG_JOURNAL>listjournal;
    listjournal.append(journal);
    QList<LOG_MSG_JOURNAL> list= LogBackend::filterJournal("",listjournal);
    EXPECT_EQ(list.at(0).daemonId,"test")<<"check the status after filterJournal()";
    EXPECT_EQ(list.at(0).daemonName,"test")<<"check the status after filterJournal()";
    EXPECT_EQ(list.at(0).dateTime,"20210202")<<"check the status after filterJournal()";
    EXPECT_EQ(list.at(0).level,"test")<<"check the status after filterJournal()";
    EXPECT_EQ(list.at(0).msg,"test")<<"check the status after filterJournal()";
    LogBackend::filterJournal("test",listjournal);
}






//zyc

TEST(DisplayContent_Constructor_UT, DisplayContent_Constructor_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    delete p;
}

void stub_endPointLinux(const QString &point, const QString &status)
{
}

TEST(DisplayContent_Constructor_UT, Dslot_normalData_UT_001)
{
    Stub stub;
    stub.set(ADDR(DebugTimeManager, endPointLinux), stub_endPointLinux);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    LOG_MSG_NORMAL test;
    test.msg = "test";
    test.dateTime = "20201231";
    test.userName = "user";
    test.eventType = "type";
    p->m_flag = Normal;
    p->m_firstLoadPageData = true;
    p->slot_normalData(QList<LOG_MSG_NORMAL> {test});
    EXPECT_EQ(p->m_flag,LOG_FLAG::Normal)<<"check the status after slot_normalData()";
    delete p;
}


TEST(DisplayContent_MainLogTableView_UT, DisplayContent_MainLogTableView_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    LogTreeView *t = p->mainLogTableView();
    EXPECT_NE(t, nullptr);
    delete p;
}

TEST(DisplayContent_initMap_UT, DisplayContent_initMap_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->initMap();
    QMap<QString, QString> map1;
    map1.insert("Warning", Dtk::Widget::DApplication::translate("Level", "Warning")); //add by Airy for bug 19167 and 19161
    map1.insert("Debug", Dtk::Widget::DApplication::translate("Level", "Debug")); //add by Airy for bug 19167 and 19161
    map1.insert("Info", Dtk::Widget::DApplication::translate("Level", "Info"));
    map1.insert("Error", Dtk::Widget::DApplication::translate("Level", "Error"));
    QMap<QString, QString> map2;
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Emergency"), "warning2.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Alert"), "warning3.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Critical"), "warning2.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Error"), "wrong.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Warning"), "warning.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Notice"), "warning.svg");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Info"), "");
    map2.insert(Dtk::Widget::DApplication::translate("Level", "Debug"), "");
    map2.insert("Warning", "warning.svg");
    map2.insert("Debug", "");
    map2.insert("Error", "wrong.svg");
    EXPECT_EQ(p->m_transDict, map1);
    EXPECT_EQ(p->m_icon_name_map, map2);
    delete p;
}
TEST(DisplayContent_initTableView_UT, DisplayContent_initTableView_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->initTableView();
    EXPECT_NE(p->m_treeView, nullptr);
    EXPECT_TRUE(p->m_pModel);
//    EXPECT_TRUE(p->m_sortData);
    EXPECT_EQ(p->m_treeView->objectName(), "mainLogTable");
    delete p;
}

TEST(DisplayContent_initConnections_UT, DisplayContent_initConnections_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->initConnections();
    delete p;
}

class DisplayContent_generateJournalFile_UT_Param
{
public:
    DisplayContent_generateJournalFile_UT_Param(int id, int Iid)
    {
        time = id;
        level = Iid;
    }
    int time;
    int level;
};

class DisplayContent_generateJournalFile_UT : public ::testing::TestWithParam<DisplayContent_generateJournalFile_UT_Param>
{
};
/**/

std::vector<DisplayContent_generateJournalFile_UT_Param> vec_DisplayContent_generateJournalFile_UT_Param {DisplayContent_generateJournalFile_UT_Param(0, -1), DisplayContent_generateJournalFile_UT_Param(0, 0), DisplayContent_generateJournalFile_UT_Param(0, 1), DisplayContent_generateJournalFile_UT_Param(0, 2), DisplayContent_generateJournalFile_UT_Param(0, 3), DisplayContent_generateJournalFile_UT_Param(0, 4), DisplayContent_generateJournalFile_UT_Param(0, 5), DisplayContent_generateJournalFile_UT_Param(0, 6), DisplayContent_generateJournalFile_UT_Param(0, 7), DisplayContent_generateJournalFile_UT_Param(1, -1), DisplayContent_generateJournalFile_UT_Param(1, 0), DisplayContent_generateJournalFile_UT_Param(1, 1), DisplayContent_generateJournalFile_UT_Param(1, 2), DisplayContent_generateJournalFile_UT_Param(1, 3), DisplayContent_generateJournalFile_UT_Param(1, 4), DisplayContent_generateJournalFile_UT_Param(1, 5), DisplayContent_generateJournalFile_UT_Param(1, 6), DisplayContent_generateJournalFile_UT_Param(1, 7), DisplayContent_generateJournalFile_UT_Param(2, -1), DisplayContent_generateJournalFile_UT_Param(2, 0), DisplayContent_generateJournalFile_UT_Param(2, 1), DisplayContent_generateJournalFile_UT_Param(2, 2), DisplayContent_generateJournalFile_UT_Param(2, 3), DisplayContent_generateJournalFile_UT_Param(2, 4), DisplayContent_generateJournalFile_UT_Param(2, 5), DisplayContent_generateJournalFile_UT_Param(2, 6), DisplayContent_generateJournalFile_UT_Param(2, 7), DisplayContent_generateJournalFile_UT_Param(3, -1), DisplayContent_generateJournalFile_UT_Param(3, 0), DisplayContent_generateJournalFile_UT_Param(3, 1), DisplayContent_generateJournalFile_UT_Param(3, 2), DisplayContent_generateJournalFile_UT_Param(3, 3), DisplayContent_generateJournalFile_UT_Param(3, 4), DisplayContent_generateJournalFile_UT_Param(3, 5), DisplayContent_generateJournalFile_UT_Param(3, 6), DisplayContent_generateJournalFile_UT_Param(3, 7), DisplayContent_generateJournalFile_UT_Param(4, -1), DisplayContent_generateJournalFile_UT_Param(4, 0), DisplayContent_generateJournalFile_UT_Param(4, 1), DisplayContent_generateJournalFile_UT_Param(4, 2), DisplayContent_generateJournalFile_UT_Param(4, 3), DisplayContent_generateJournalFile_UT_Param(4, 4), DisplayContent_generateJournalFile_UT_Param(4, 5), DisplayContent_generateJournalFile_UT_Param(4, 6), DisplayContent_generateJournalFile_UT_Param(4, 7), DisplayContent_generateJournalFile_UT_Param(5, -1), DisplayContent_generateJournalFile_UT_Param(5, 0), DisplayContent_generateJournalFile_UT_Param(5, 1), DisplayContent_generateJournalFile_UT_Param(5, 2), DisplayContent_generateJournalFile_UT_Param(5, 3), DisplayContent_generateJournalFile_UT_Param(5, 4), DisplayContent_generateJournalFile_UT_Param(5, 5), DisplayContent_generateJournalFile_UT_Param(5, 6), DisplayContent_generateJournalFile_UT_Param(5, 7)};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateJournalFile_UT, ::testing::ValuesIn(vec_DisplayContent_generateJournalFile_UT_Param));

TEST_P(DisplayContent_generateJournalFile_UT, DisplayContent_generateJournalFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(LogFileParser, parseByJournal), LogFileParser_parseByJournal);
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_generateJournalFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->generateJournalFile(param.time, param.level);
    p->deleteLater();
}
TEST(DisplayContent_createJournalTableStart_UT, DisplayContent_createJournalTableStart_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    for (int i = 0; i < 100; ++i) {
        LOG_MSG_JOURNAL item;
        item.msg = "";
        item.level = "";
        item.daemonId = "";
        item.dateTime = "";
        item.hostName = "";
        item.daemonName = "";
        list.append(item);
    }
    p->createJournalTableStart(list);
    delete p;
}
TEST(DisplayContent_createJournalTableForm_UT, DisplayContent_createJournalTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->createJournalTableForm();
    QStringList a;
    a << Dtk::Widget::DApplication::translate("Table", "Level")
      << Dtk::Widget::DApplication::translate("Table", "Process") // modified by Airy
      << Dtk::Widget::DApplication::translate("Table", "Date and Time")
      << Dtk::Widget::DApplication::translate("Table", "Info")
      << Dtk::Widget::DApplication::translate("Table", "User")
      << Dtk::Widget::DApplication::translate("Table", "PID");
    bool rs = true;
    for (int i = 0; i < a.size(); ++i) {
        if (p->m_pModel->horizontalHeaderItem(i)->text() != a.value(i)) {
            rs = false;
        }
    }
    EXPECT_EQ(rs, true);
    delete p;
}

class DisplayContent_generateDpkgFile_UT_Param
{
public:
    explicit DisplayContent_generateDpkgFile_UT_Param(int id)
    {
        time = id;
    }
    int time;
};

class DisplayContent_generateDpkgFile_UT : public ::testing::TestWithParam<DisplayContent_generateDpkgFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateDpkgFile_UT, ::testing::Values(DisplayContent_generateDpkgFile_UT_Param(0), DisplayContent_generateDpkgFile_UT_Param(1), DisplayContent_generateDpkgFile_UT_Param(2), DisplayContent_generateDpkgFile_UT_Param(3), DisplayContent_generateDpkgFile_UT_Param(4), DisplayContent_generateDpkgFile_UT_Param(5)));

TEST_P(DisplayContent_generateDpkgFile_UT, DisplayContent_generateDpkgFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByDpkg), LogFileParser_parseByDpkg);
    DisplayContent_generateDpkgFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Utils::sleep(200);
    p->generateDpkgFile(param.time);
    p->deleteLater();
}

TEST(DisplayContent_createDpkgTable_UT, DisplayContent_createDpkgTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    QList<LOG_MSG_DPKG> list;
    for (int i = 0; i < 100; ++i) {
        LOG_MSG_DPKG item;
        item.msg = "";
        item.dateTime = "";
        item.action = "";
        list.append(item);
    }
    p->createDpkgTableStart(list);
    delete p;
}

class DisplayContent_generateKernFile_UT_Param
{
public:
    explicit DisplayContent_generateKernFile_UT_Param(int id)
    {
        time = id;
    }
    int time;
};
void parseByKern(void *obj, KERN_FILTERS &iKernFilter)
{
    qDebug() << "parseByKern---";
}
class DisplayContent_generateKernFile_UT : public ::testing::TestWithParam<DisplayContent_generateKernFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateKernFile_UT, ::testing::Values(DisplayContent_generateKernFile_UT_Param(0), DisplayContent_generateKernFile_UT_Param(1), DisplayContent_generateKernFile_UT_Param(2), DisplayContent_generateKernFile_UT_Param(3), DisplayContent_generateKernFile_UT_Param(4), DisplayContent_generateKernFile_UT_Param(5)));

TEST_P(DisplayContent_generateKernFile_UT, DisplayContent_generateKernFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, doWork), stub_jounalWorkRun);
    stub.set(ADDR(JournalBootWork, doWork),stub_jounalWorkRun);
    DisplayContent_generateKernFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Utils::sleep(200);
    stub.set(ADDR(LogFileParser, parseByKern), parseByKern);
    p->generateKernFile(param.time);
    p->deleteLater();
}

TEST(DisplayContent_createKernTableForm_UT, DisplayContent_createKernTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->createKernTableForm();
    QStringList a;
    a << Dtk::Widget::DApplication::translate("Table", "Date and Time")
      << Dtk::Widget::DApplication::translate("Table", "User") // modified by Airy
      << Dtk::Widget::DApplication::translate("Table", "Process")
      << Dtk::Widget::DApplication::translate("Table", "Info");
    bool rs = true;
    for (int i = 0; i < a.size(); ++i) {
        if (p->m_pModel->horizontalHeaderItem(i)->text() != a.value(i)) {
            rs = false;
        }
    }
    EXPECT_EQ(rs, true);
    delete p;
}

TEST(DisplayContent_createOOCTableForm_UT, DisplayContent_createOOCTableForm_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->createOOCTableForm();
    QStringList a;
    a << DApplication::translate("Table", "File Name")
      << DApplication::translate("Table", "Time Modified");
    bool rs = true;
    for (int i = 0; i < a.size(); ++i) {
        if (p->m_pModel->horizontalHeaderItem(i)->text() != a.value(i)) {
            rs = false;
        }
    }
    EXPECT_EQ(rs, true);
    p->deleteLater();
}

TEST(DisplayContent_createKernTable_UT, DisplayContent_createKernTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    LOG_MSG_JOURNAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.daemonId = "1";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.hostName = "test_host";
        item.daemonName = "test_daemon";
        list.append(item);
    }
    p->createKernTable(list);
    p->deleteLater();
}

TEST(DisplayContent_createOOCTable_UT, DisplayContent_createOOCTable_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_FILE_OTHERORCUSTOM> list;
    for (int i = 0; i < 100; ++i) {
        LOG_FILE_OTHERORCUSTOM data;
        data.name = "deepin-installer-init.log";
        data.path = "/var/log/deepin-installer-init.log";
        list.append(data);
    }
    p->createOOCTable(list);
    p->deleteLater();
}

TEST(DisplayContent_insertKernTable_UT, DisplayContent_insertKernTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    LOG_MSG_JOURNAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.daemonId = "1";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.hostName = "test_host";
        item.daemonName = "test_daemon";
        list.append(item);
    }
    p->insertKernTable(list, 0, list.size());
    p->deleteLater();
}

class DisplayContent_generateAppFile_UT_Param
{
public:
    explicit DisplayContent_generateAppFile_UT_Param(int id)
    {
        time = id;
    }
    int time;
};

class DisplayContent_generateAppFile_UT : public ::testing::TestWithParam<DisplayContent_generateAppFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateAppFile_UT, ::testing::Values(DisplayContent_generateAppFile_UT_Param(0), DisplayContent_generateAppFile_UT_Param(1), DisplayContent_generateAppFile_UT_Param(2), DisplayContent_generateAppFile_UT_Param(3), DisplayContent_generateAppFile_UT_Param(4), DisplayContent_generateAppFile_UT_Param(5)));

TEST_P(DisplayContent_generateAppFile_UT, DisplayContent_generateAppFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByApp), LogFileParser_parseByApp);
    DisplayContent_generateAppFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Utils::sleep(200);
    p->generateAppFile("", param.time, 7, "");
    p->deleteLater();
}

TEST(DisplayContent_createAppTableForm_UT, DisplayContent_createAppTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->createAppTableForm();
    QStringList a;
    a << Dtk::Widget::DApplication::translate("Table", "Level")
      << Dtk::Widget::DApplication::translate("Table", "Date and Time") // modified by Airy
      << Dtk::Widget::DApplication::translate("Table", "Source")
      << Dtk::Widget::DApplication::translate("Table", "Info");
    bool rs = true;
    for (int i = 0; i < a.size(); ++i) {
        if (p->m_pModel->horizontalHeaderItem(i)->text() != a.value(i)) {
            rs = false;
        }
    }
    EXPECT_EQ(rs, true);
    delete p;
}

TEST(DisplayContent_createAppTable_UT, DisplayContent_createAppTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_APPLICATOIN> list;
    LOG_MSG_APPLICATOIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.src = "test_src";
        list.append(item);
    }
    p->createAppTable(list);
    p->deleteLater();
}
TEST(DisplayContent_createBootTable_UT, DisplayContent_createBootTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_BOOT> list;
    LOG_MSG_BOOT item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.status = "OK";
        list.append(item);
    }
    p->createBootTable(list);
    p->deleteLater();
}

TEST(DisplayContent_createXorgTable_UT, DisplayContent_createXorgTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_XORG> list;
    LOG_MSG_XORG item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.offset = "3.541";
        list.append(item);
    }
    p->createXorgTable(list);
    p->deleteLater();
}

class DisplayContent_generateXorgFile_UT_Param
{
public:
    explicit DisplayContent_generateXorgFile_UT_Param(int id)
    {
        time = id;
    }
    int time;
};

class DisplayContent_generateXorgFile_UT : public ::testing::TestWithParam<DisplayContent_generateXorgFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateXorgFile_UT, ::testing::Values(DisplayContent_generateXorgFile_UT_Param(0), DisplayContent_generateXorgFile_UT_Param(1), DisplayContent_generateXorgFile_UT_Param(2), DisplayContent_generateXorgFile_UT_Param(3), DisplayContent_generateXorgFile_UT_Param(4), DisplayContent_generateXorgFile_UT_Param(5)));

void DisplayContent_generateXorgFile_UT_parseByXlog(XORG_FILTERS &iXorgFilter)
{
    return;
}

TEST_P(DisplayContent_generateXorgFile_UT, DisplayContent_generateXorgFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByXlog), DisplayContent_generateXorgFile_UT_parseByXlog);
    DisplayContent_generateXorgFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Utils::sleep(200);
    p->generateXorgFile(param.time);
    delete p;
}

TEST(DisplayContent_creatKwinTable_UT, DisplayContent_creatKwinTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_KWIN> list;
    LOG_MSG_KWIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        list.append(item);
    }
    p->creatKwinTable(list);
    p->deleteLater();
}

TEST(DisplayContent_generateKwinFile_UT, DisplayContent_generateKwinFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByKwin), LogFileParser_parseByKwin);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    KWIN_FILTERS f;
    f.msg = "";
    p->generateKwinFile(f);
    p->deleteLater();
}

TEST(DisplayContent_createNormalTable_UT, DisplayContent_createNormalTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_NORMAL> list;
    LOG_MSG_NORMAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.userName = "test_user";
        item.eventType = "Login";
        list.append(item);
    }
    p->createNormalTable(list);
    p->deleteLater();
}

TEST(DisplayContent_generateOOCFile_UT, DisplayContent_generateOOCFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(LogFileParser, parseByOOC), LogFileParser_parseByOOC);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->generateOOCFile("/var/log/deepin-installer-init.log");
    p->deleteLater();
}

class DisplayContent_generateNormalFile_UT_Param
{
public:
    explicit DisplayContent_generateNormalFile_UT_Param(int id)
    {
        time = id;
    }
    int time;
};

class DisplayContent_generateNormalFile_UT : public ::testing::TestWithParam<DisplayContent_generateNormalFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateNormalFile_UT, ::testing::Values(DisplayContent_generateNormalFile_UT_Param(0), DisplayContent_generateNormalFile_UT_Param(1), DisplayContent_generateNormalFile_UT_Param(2), DisplayContent_generateNormalFile_UT_Param(3), DisplayContent_generateNormalFile_UT_Param(4), DisplayContent_generateNormalFile_UT_Param(5)));

TEST_P(DisplayContent_generateNormalFile_UT, DisplayContent_generateNormalFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByNormal), LogFileParser_parseByNormal);

    DisplayContent_generateNormalFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Utils::sleep(200);
    p->generateNormalFile(param.time);
    p->deleteLater();
}

TEST(DisplayContent_insertJournalTable_UT, DisplayContent_insertJournalTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    LOG_MSG_JOURNAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.daemonId = "1";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.hostName = "test_host";
        item.daemonName = "test_daemon";
        list.append(item);
    }
    p->insertJournalTable(list, 0, list.size());
    p->deleteLater();
}

class DisplayContent_getAppName_UT_Param
{
public:
    DisplayContent_getAppName_UT_Param(const QString &iPath, const QString &iResult)
        : path(iPath)
        , rs(iResult)
    {
    }
    QString path;
    QString rs;
};

class DisplayContent_getAppName_UT : public ::testing::TestWithParam<DisplayContent_getAppName_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_getAppName_UT, ::testing::Values(DisplayContent_getAppName_UT_Param("", ""), DisplayContent_getAppName_UT_Param("deepin-log-viewer.log", "日志收集工具"), DisplayContent_getAppName_UT_Param("deepin-log-viewer", "日志收集工具"), DisplayContent_getAppName_UT_Param("/test/deepin-log-viewer.log", "日志收集工具")));

TEST_P(DisplayContent_getAppName_UT, DisplayContent_getAppName_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_getAppName_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QString result = p->getAppName(param.path);
    qDebug() << param.path << "result" << result;
    //  EXPECT_EQ(result, param.rs);
    p->deleteLater();
}

TEST(DisplayContent_isAuthProcessAlive_UT, DisplayContent_isAuthProcessAlive_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->isAuthProcessAlive();
    p->deleteLater();
}

class DisplayContent_generateJournalBootFile_UT_Param
{
public:
    explicit DisplayContent_generateJournalBootFile_UT_Param(int id)
    {
        level = id;
    }
    int level;
};

class DisplayContent_generateJournalBootFile_UT : public ::testing::TestWithParam<DisplayContent_generateJournalBootFile_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_generateJournalBootFile_UT, ::testing::Values(DisplayContent_generateJournalBootFile_UT_Param(0), DisplayContent_generateJournalBootFile_UT_Param(1), DisplayContent_generateJournalBootFile_UT_Param(2), DisplayContent_generateJournalBootFile_UT_Param(3), DisplayContent_generateJournalBootFile_UT_Param(4), DisplayContent_generateJournalBootFile_UT_Param(5), DisplayContent_generateJournalBootFile_UT_Param(6), DisplayContent_generateJournalBootFile_UT_Param(7)));

TEST_P(DisplayContent_generateJournalBootFile_UT, DisplayContent_generateJournalBootFile_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogFileParser, parseByJournalBoot), LogFileParser_parseByJournalBoot);
    DisplayContent_generateJournalBootFile_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->generateJournalBootFile(param.level);
    p->deleteLater();
}

TEST(DisplayContent_createJournalBootTableStart_UT, DisplayContent_createJournalBootTableStart_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    for (int i = 0; i < 100; ++i) {
        LOG_MSG_JOURNAL item;
        item.msg = "";
        item.level = "";
        item.daemonId = "";
        item.dateTime = "";
        item.hostName = "";
        item.daemonName = "";
        list.append(item);
    }
    //    p->createJournalBootTableStart(list);
    delete p;
}
TEST(DisplayContent_createJournalBootTableForm_UT, DisplayContent_createJournalBootTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->createJournalBootTableForm();
    QStringList a;
    a << Dtk::Widget::DApplication::translate("Table", "Level")
      << Dtk::Widget::DApplication::translate("Table", "Process")
      << Dtk::Widget::DApplication::translate("Table", "Date and Time") // modified by Airy
      << Dtk::Widget::DApplication::translate("Table", "Info")
      << Dtk::Widget::DApplication::translate("Table", "User")
      << Dtk::Widget::DApplication::translate("Table", "PID");
    bool rs = true;
    for (int i = 0; i < a.size(); ++i) {
        if (p->m_pModel->horizontalHeaderItem(i)->text() != a.value(i)) {
            rs = false;
        }
    }
    EXPECT_EQ(rs, true);
    delete p;
}

TEST(DisplayContent_insertJournalBootTable_UT, DisplayContent_insertJournalBootTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    LOG_MSG_JOURNAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.daemonId = "1";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.hostName = "test_host";
        item.daemonName = "test_daemon";
        list.append(item);
    }
    p->insertJournalBootTable(list, 0, list.size());
    p->deleteLater();
}

TEST(DisplayContent_slot_tableItemClicked_UT, DisplayContent_slot_tableItemClicked_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->slot_tableItemClicked(QModelIndex());
    p->deleteLater();
}

TEST(DisplayContent_slot_valueChanged_dConfig_or_gSetting_UT, DisplayContent_slot_valueChanged_dConfig_or_gSetting_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->slot_valueChanged_dConfig_or_gSetting("customLogFiles");
    p->deleteLater();
}

TEST(DisplayContent_slot_requestShowRightMenu_UT, DisplayContent_slot_requestShowRightMenu_UT_001)
{
    Stub stub;
    stub.set((QAction * (QMenu::*)(const QPoint &, QAction *)) ADDR(QMenu, exec), stub_menu_exec);

    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QPoint point(20, 10);
    p->m_flag = OtherLog;
    QStandardItem * standItem = new QStandardItem ();
    standItem->setData("path", Qt::UserRole + 2);
    p->m_pModel->appendRow(QList<QStandardItem*>()<<new QStandardItem ()<<new QStandardItem ());
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->slot_requestShowRightMenu(point);
    p->deleteLater();
}

class DisplayContent_slot_BtnSelected_UT_Param
{
public:
    explicit DisplayContent_slot_BtnSelected_UT_Param(int iIndex)
    {
        index = iIndex;
    }
    int index;
};

class DisplayContent_slot_BtnSelected_UT : public ::testing::TestWithParam<DisplayContent_slot_BtnSelected_UT_Param>
{
};

const char *slot_BtnSelected_ModelIndex_data = "";
INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_BtnSelected_UT, ::testing::Values(DisplayContent_slot_BtnSelected_UT_Param(0), DisplayContent_slot_BtnSelected_UT_Param(1), DisplayContent_slot_BtnSelected_UT_Param(2), DisplayContent_slot_BtnSelected_UT_Param(3), DisplayContent_slot_BtnSelected_UT_Param(4), DisplayContent_slot_BtnSelected_UT_Param(5), DisplayContent_slot_BtnSelected_UT_Param(6), DisplayContent_slot_BtnSelected_UT_Param(7), DisplayContent_slot_BtnSelected_UT_Param(8)));
QVariant slot_BtnSelected_ModelIndex_data_Func(void *obj, int arole)
{
    Q_UNUSED(obj);
    Q_UNUSED(arole);
    return QString(slot_BtnSelected_ModelIndex_data);
}
void DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile(int id, const QString &iSearchStr = "")
{
    qDebug() << "DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile--";
}

void DisplayContent_slot_BtnSelected_UT_generateJournalFile(int id, int lId, const QString &iSearchStr = "")
{
}
void DisplayContent_slot_BtnSelected_UT_generateAppFile(QString path, int id, int lId, const QString &iSearchStr = "")
{
    Q_UNUSED(path);
    Q_UNUSED(id);
    Q_UNUSED(lId);
}
void DisplayContent_slot_BtnSelected_UT_generateXorgFile(int id)
{
}

void DisplayContent_slot_BtnSelected_UT_generateKwinFile(KWIN_FILTERS iFilters)
{
}

void DisplayContent_slot_BtnSelected_UT_generateBootFile()
{
}

TEST_P(DisplayContent_slot_BtnSelected_UT, DisplayContent_slot_BtnSelected_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_slot_BtnSelected_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    switch (param.index) {
    case 0:
        slot_BtnSelected_ModelIndex_data = JOUR_TREE_DATA;
        break;
    case 1:
        slot_BtnSelected_ModelIndex_data = BOOT_KLU_TREE_DATA;
        break;
    case 2:
        slot_BtnSelected_ModelIndex_data = DPKG_TREE_DATA;
        break;
    case 3:
        slot_BtnSelected_ModelIndex_data = KERN_TREE_DATA;
        break;
    case 4:
        slot_BtnSelected_ModelIndex_data = APP_TREE_DATA;
        break;
    case 5:
        slot_BtnSelected_ModelIndex_data = XORG_TREE_DATA;
        break;
    case 6:
        slot_BtnSelected_ModelIndex_data = LAST_TREE_DATA;
        break;
    case 7:
        slot_BtnSelected_ModelIndex_data = ".cache";
        break;
    case 8:
        slot_BtnSelected_ModelIndex_data = "";
        break;
    default:
        break;
    }

    stub.set(ADDR(QModelIndex, data), slot_BtnSelected_ModelIndex_data_Func);
    stub.set(ADDR(DisplayContent, generateKernFile), DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile);
    stub.set(ADDR(DisplayContent, generateJournalFile), DisplayContent_slot_BtnSelected_UT_generateJournalFile);
    stub.set(ADDR(DisplayContent, generateDpkgFile), DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile);
    stub.set(ADDR(DisplayContent, generateAppFile), DisplayContent_slot_BtnSelected_UT_generateAppFile);
    stub.set(ADDR(DisplayContent, generateXorgFile), DisplayContent_slot_BtnSelected_UT_generateXorgFile);
    stub.set(ADDR(DisplayContent, generateKwinFile), DisplayContent_slot_BtnSelected_UT_generateKwinFile);
    stub.set(ADDR(DisplayContent, generateNormalFile), DisplayContent_slot_BtnSelected_UT_generateXorgFile);
    stub.set(ADDR(DisplayContent, generateJournalBootFile), DisplayContent_slot_BtnSelected_UT_generateJournalFile);
    stub.set(ADDR(DisplayContent, generateBootFile), DisplayContent_slot_BtnSelected_UT_generateBootFile);
    p->slot_BtnSelected(0, 0, QModelIndex());

    p->deleteLater();
}

TEST(DisplayContent_slot_appLogs_UT, DisplayContent_slot_appLogs_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    stub.set(ADDR(DisplayContent, generateAppFile), DisplayContent_slot_BtnSelected_UT_generateAppFile);
    p->slot_appLogs(1, Utils::homePath + "/.cache/deepin/deepin-log-viewer/deepin-log-viewer.log");
    p->deleteLater();
}

class DisplayContent_slot_logCatelogueClicked_UT_Param
{
public:
    explicit DisplayContent_slot_logCatelogueClicked_UT_Param(int iIndex)
    {
        index = iIndex;
    }
    int index;
};

class DisplayContent_slot_logCatelogueClicked_UT : public ::testing::TestWithParam<DisplayContent_slot_logCatelogueClicked_UT_Param>
{
};

QString slot_logCatelogueClicked_ModelIndex_data = "";
INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_logCatelogueClicked_UT, ::testing::Values(DisplayContent_slot_logCatelogueClicked_UT_Param(0), DisplayContent_slot_logCatelogueClicked_UT_Param(1), DisplayContent_slot_logCatelogueClicked_UT_Param(2), DisplayContent_slot_logCatelogueClicked_UT_Param(3), DisplayContent_slot_logCatelogueClicked_UT_Param(4), DisplayContent_slot_logCatelogueClicked_UT_Param(5), DisplayContent_slot_logCatelogueClicked_UT_Param(6), DisplayContent_slot_logCatelogueClicked_UT_Param(7), DisplayContent_slot_logCatelogueClicked_UT_Param(8), DisplayContent_slot_logCatelogueClicked_UT_Param(9)));
QVariant slot_logCatelogueClicked_ModelIndex_data_Func(void *obj, int arole)
{
    return QString(slot_logCatelogueClicked_ModelIndex_data);
}
bool slot_logCatelogueClicked_ModelIndex_isValid_Func(void *obj)
{
    return true;
}

QStringList stub_getFileInfo(const QString &flag)
{
    Q_UNUSED(flag);
    return QStringList() << "test";
}

TEST_P(DisplayContent_slot_logCatelogueClicked_UT, DisplayContent_slot_logCatelogueClicked_UT_001)
{
    DisplayContent_slot_logCatelogueClicked_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    switch (param.index) {
    case 0:
        slot_logCatelogueClicked_ModelIndex_data = JOUR_TREE_DATA;
        break;
    case 1:
        slot_logCatelogueClicked_ModelIndex_data = DPKG_TREE_DATA;
        break;
    case 2:
        slot_logCatelogueClicked_ModelIndex_data = XORG_TREE_DATA;
        break;
    case 3:
        slot_logCatelogueClicked_ModelIndex_data = BOOT_TREE_DATA;
        break;
    case 4:
        slot_logCatelogueClicked_ModelIndex_data = KERN_TREE_DATA;
        break;
    case 5:
        slot_logCatelogueClicked_ModelIndex_data = APP_TREE_DATA;
        break;
    case 6:
        slot_logCatelogueClicked_ModelIndex_data = LAST_TREE_DATA;
        break;
    case 7:
        slot_logCatelogueClicked_ModelIndex_data = KWIN_TREE_DATA;
        break;
    case 8:
        slot_logCatelogueClicked_ModelIndex_data = BOOT_KLU_TREE_DATA;
        break;
    case 9:
        slot_logCatelogueClicked_ModelIndex_data = "";
        break;
    default:
        break;
    }
    stub.set(ADDR(DisplayContent, generateKernFile), DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile);
    stub.set(ADDR(DisplayContent, generateJournalFile), DisplayContent_slot_BtnSelected_UT_generateJournalFile);
    stub.set(ADDR(DisplayContent, generateDpkgFile), DisplayContent_slot_BtnSelected_UT_DisplayContent_generateKernFile);
    stub.set(ADDR(DisplayContent, generateAppFile), DisplayContent_slot_BtnSelected_UT_generateAppFile);
    stub.set(ADDR(DisplayContent, generateXorgFile), DisplayContent_slot_BtnSelected_UT_generateXorgFile);
    stub.set(ADDR(DisplayContent, generateKwinFile), DisplayContent_slot_BtnSelected_UT_generateKwinFile);
    stub.set(ADDR(DisplayContent, generateNormalFile), DisplayContent_slot_BtnSelected_UT_generateXorgFile);
    stub.set(ADDR(DisplayContent, generateJournalBootFile), DisplayContent_slot_BtnSelected_UT_generateJournalFile);
    stub.set(ADDR(DisplayContent, generateBootFile), DisplayContent_slot_BtnSelected_UT_generateBootFile);
    stub.set(ADDR(QModelIndex, data), slot_logCatelogueClicked_ModelIndex_data_Func);
    stub.set(ADDR(QModelIndex, isValid), slot_logCatelogueClicked_ModelIndex_isValid_Func);
    stub.set(ADDR(DLDBusHandler, getFileInfo), stub_getFileInfo);
    p->m_flag = KERN;
    p->slot_logCatelogueClicked(QModelIndex());
    p->deleteLater();
}

class DisplayContent_slot_exportClicked_UT_Param
{
public:
    explicit DisplayContent_slot_exportClicked_UT_Param(int iIndex)
    {
        index = iIndex;
    }
    int index;
};

class DisplayContent_slot_exportClicked_UT : public ::testing::TestWithParam<DisplayContent_slot_exportClicked_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_exportClicked_UT, ::testing::Values(DisplayContent_slot_exportClicked_UT_Param(0), DisplayContent_slot_exportClicked_UT_Param(1), DisplayContent_slot_exportClicked_UT_Param(2), DisplayContent_slot_exportClicked_UT_Param(3), DisplayContent_slot_exportClicked_UT_Param(4), DisplayContent_slot_exportClicked_UT_Param(5), DisplayContent_slot_exportClicked_UT_Param(6), DisplayContent_slot_exportClicked_UT_Param(7), DisplayContent_slot_exportClicked_UT_Param(8), DisplayContent_slot_exportClicked_UT_Param(9)));
TEST_P(DisplayContent_slot_exportClicked_UT, DisplayContent_slot_exportClicked_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_slot_exportClicked_UT_Param param = GetParam();
    p->deleteLater();
}
QString slot_exportClicked_ModelIndex_data = "";


TEST(DisplayContent_slot_statusChagned_UT, DisplayContent_slot_statusChagned_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), QThreadPool_start);
    stub.set(ADDR(QThread, start), QThread_start);
    p->slot_statusChagned("OK");
    p->deleteLater();
}

TEST(DisplayContent_slot_dpkgFinished_UT, DisplayContent_slot_dpkgFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
       stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), QThreadPool_start);
    stub.set(ADDR(QThread, start), QThread_start);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    QList<LOG_MSG_DPKG> list;
    for (int i = 0; i < 100; ++i) {
        LOG_MSG_DPKG item;
        item.msg = "";
        item.dateTime = "";
        item.action = "";
        list.append(item);
    }
    p->m_flag = DPKG;
    p->slot_dpkgFinished();
    p->m_flag = NONE;
    p->slot_dpkgFinished();
    delete p;
}

TEST(DisplayContent_slot_XorgFinished_UT, DisplayContent_slot_XorgFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), QThreadPool_start);
    stub.set(ADDR(QThread, start), QThread_start);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_XORG> list;
    LOG_MSG_XORG item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.offset = "3.541";
        list.append(item);
    }
    p->m_flag = XORG;
    p->slot_XorgFinished();
    p->m_flag = NONE;
    p->slot_XorgFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_bootFinished_UT, DisplayContent_slot_bootFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_BOOT> list;
    LOG_MSG_BOOT item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.status = "OK";
        list.append(item);
    }
    p->m_flag = BOOT;
    p->slot_bootFinished();
    p->m_flag = NONE;
    p->slot_bootFinished();
    p->deleteLater();
}
TEST(DisplayContent_slot_kernFinished_UT, DisplayContent_slot_kernFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    LOG_MSG_JOURNAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.daemonId = "1";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.hostName = "test_host";
        item.daemonName = "test_daemon";
        list.append(item);
    }
    p->m_flag = KERN;
    p->slot_kernFinished();
    p->m_flag = NONE;
    p->slot_kernFinished();
    p->deleteLater();
}
TEST(DisplayContent_slot_kwinFinished_UT, DisplayContent_slot_kwinFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_KWIN> list;
    LOG_MSG_KWIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        list.append(item);
    }
    p->m_flag = Kwin;
    p->slot_kwinFinished();
    p->m_flag = NONE;
    p->slot_kwinFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_journalBootFinished_UT, DisplayContent_slot_journalBootFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->slot_journalBootFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_OOCFinished_UT, DisplayContent_slot_OOCFinished_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QStandardItem * standItem = new QStandardItem ();
    standItem->setData("path", Qt::UserRole + 2);
    p->m_pModel->appendRow(QList<QStandardItem*>()<<new QStandardItem ()<<new QStandardItem ());
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->m_pLogBackend->m_OOCCurrentIndex = 1;
    p->m_flag = OtherLog;
    p->slot_OOCFinished();
    p->slot_OOCFinished();
    p->m_flag = CustomLog;
    p->slot_OOCFinished();
    p->slot_OOCFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_OOCData_UT, DisplayContent_slot_OOCData_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QStandardItem * standItem = new QStandardItem ();
    standItem->setData("path", Qt::UserRole + 2);
    p->m_pModel->appendRow(QList<QStandardItem*>()<<new QStandardItem ()<<new QStandardItem ());
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->m_pLogBackend->m_OOCCurrentIndex = 1;
    p->m_flag = OtherLog;
    p->slot_OOCData("data");
    p->m_flag = CustomLog;
    p->slot_OOCData("data");
    p->deleteLater();
}

class DisplayContent_slot_journalData_UT_Param
{
public:
    DisplayContent_slot_journalData_UT_Param(LOG_FLAG iFlag, bool iIndexEqual, bool iListIsEmpty, bool iFirstLoadPageData)
        : m_flag(iFlag)
        , indexEqual(iIndexEqual)
        , listIsEmpty(iListIsEmpty)
        , m_firstLoadPageData(iFirstLoadPageData)
    {
    }
    LOG_FLAG m_flag;
    bool indexEqual;
    bool listIsEmpty;
    bool m_firstLoadPageData;
};

class DisplayContent_slot_journalData_UT : public ::testing::TestWithParam<DisplayContent_slot_journalData_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_journalData_UT, ::testing::Values(DisplayContent_slot_journalData_UT_Param(JOURNAL, true, true, true), DisplayContent_slot_journalData_UT_Param(JOURNAL, true, true, false), DisplayContent_slot_journalData_UT_Param(JOURNAL, true, false, true), DisplayContent_slot_journalData_UT_Param(JOURNAL, true, false, false), DisplayContent_slot_journalData_UT_Param(JOURNAL, false, true, true), DisplayContent_slot_journalData_UT_Param(JOURNAL, false, true, false), DisplayContent_slot_journalData_UT_Param(JOURNAL, false, false, true), DisplayContent_slot_journalData_UT_Param(JOURNAL, false, false, false), DisplayContent_slot_journalData_UT_Param(NONE, true, true, true), DisplayContent_slot_journalData_UT_Param(NONE, true, true, false), DisplayContent_slot_journalData_UT_Param(NONE, true, false, true), DisplayContent_slot_journalData_UT_Param(NONE, true, false, false), DisplayContent_slot_journalData_UT_Param(NONE, false, true, true), DisplayContent_slot_journalData_UT_Param(NONE, false, true, false), DisplayContent_slot_journalData_UT_Param(NONE, false, false, true), DisplayContent_slot_journalData_UT_Param(NONE, false, false, false)));

TEST_P(DisplayContent_slot_journalData_UT, DisplayContent_slot_journalData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_slot_journalData_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    if (!param.listIsEmpty) {
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
    }

    p->m_flag = param.m_flag;
    p->m_pLogBackend->m_journalCurrentIndex = 0;
    p->m_firstLoadPageData = param.m_firstLoadPageData;
    p->slot_journalData(list);
    p->deleteLater();
}

class DisplayContent_slot_journalBootData_UT_Param
{
public:
    DisplayContent_slot_journalBootData_UT_Param(LOG_FLAG iFlag, bool iIndexEqual, bool iListIsEmpty, bool iFirstLoadPageData)
        : m_flag(iFlag)
        , indexEqual(iIndexEqual)
        , listIsEmpty(iListIsEmpty)
        , m_firstLoadPageData(iFirstLoadPageData)
    {
    }
    LOG_FLAG m_flag;
    bool indexEqual;
    bool listIsEmpty;
    bool m_firstLoadPageData;
};

class DisplayContent_slot_journalBootData_UT : public ::testing::TestWithParam<DisplayContent_slot_journalBootData_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_journalBootData_UT, ::testing::Values(DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, true, true, true), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, true, true, false), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, true, false, true), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, true, false, false), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, false, true, true), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, false, true, false), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, false, false, true), DisplayContent_slot_journalBootData_UT_Param(BOOT_KLU, false, false, false), DisplayContent_slot_journalBootData_UT_Param(NONE, true, true, true), DisplayContent_slot_journalBootData_UT_Param(NONE, true, true, false), DisplayContent_slot_journalBootData_UT_Param(NONE, true, false, true), DisplayContent_slot_journalBootData_UT_Param(NONE, true, false, false), DisplayContent_slot_journalBootData_UT_Param(NONE, false, true, true), DisplayContent_slot_journalBootData_UT_Param(NONE, false, true, false), DisplayContent_slot_journalBootData_UT_Param(NONE, false, false, true), DisplayContent_slot_journalBootData_UT_Param(NONE, false, false, false)));

TEST_P(DisplayContent_slot_journalBootData_UT, DisplayContent_slot_journalBootData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_slot_journalBootData_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_JOURNAL> list;
    if (!param.listIsEmpty) {
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
    }

    p->m_flag = param.m_flag;
    p->m_pLogBackend->m_journalBootCurrentIndex = 0;
    p->m_firstLoadPageData = param.m_firstLoadPageData;
    int index = param.indexEqual ? 0 : 1;
    p->slot_journalBootData(list);
    p->deleteLater();
}

TEST(DisplayContent_slot_applicationFinished_UT, DisplayContent_slot_applicationFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_APPLICATOIN> list;
    LOG_MSG_APPLICATOIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.src = "test_src";
        list.append(item);
    }
    p->m_flag = APP;
    p->slot_applicationFinished();
    p->m_flag = NONE;
    p->slot_applicationFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_NormalFinished_UT, DisplayContent_NormalFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Normal;
    p->slot_normalFinished();
    p->m_flag = NONE;
    p->slot_normalFinished();
    p->deleteLater();
}
TEST(DisplayContent_slot_themeChanged_UT, DisplayContent_slot_themeChanged_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->deleteLater();
}

TEST(DisplayContent_resizeEvent_UT, DisplayContent_resizeEvent_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->resizeEvent(nullptr);
    p->deleteLater();
}

////TEST(DisplayContent_paintEvent_UT, DisplayContent_paintEvent_UT_001)
////{
////    DisplayContent *p = new DisplayContent(nullptr);
////    EXPECT_NE(p, nullptr);
////    p->paintEvent(new QPaintEvent(p->rect()));
////    p->deleteLater();
////}
class DisplayContent_slot_vScrollValueChanged_UT_Param
{
public:
    DisplayContent_slot_vScrollValueChanged_UT_Param(LOG_FLAG iFlag, bool iIsTreeView, bool iIsTreeViewHeight, bool iIsLastHeight, bool iIsLoadData, bool iIsOutLoad)
    {
        m_flag = iFlag;
        isTreeView = iIsTreeView;
        isTreeViewHeight = iIsTreeViewHeight;
        isLastHeight = iIsLastHeight;
        isLoadData = iIsLoadData;
        isOutLoad = iIsOutLoad;
    }
    LOG_FLAG m_flag;
    bool isTreeView;
    bool isTreeViewHeight;
    bool isLastHeight;
    bool isLoadData;
    bool isOutLoad;
};

class DisplayContent_slot_vScrollValueChanged_UT : public ::testing::TestWithParam<DisplayContent_slot_vScrollValueChanged_UT_Param>
{
};
int DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight = -1;
int DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight_Func(void *obj)
{
    return DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight;
}

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_vScrollValueChanged_UT, ::testing::Values(DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, false, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, true, false, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, true, true, false, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, true, true, true, false, true), DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, true, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(JOURNAL, true, true, true, true, false), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, false, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, true, false, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, true, true, false, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, true, true, true, false, true), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, true, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(BOOT_KLU, true, true, true, true, false), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, false, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, true, false, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, true, true, false, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, true, true, true, false, true), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, true, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(APP, true, true, true, true, false), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, false, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, true, false, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, true, true, false, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, true, true, true, false, true), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, true, true, true, true, true), DisplayContent_slot_vScrollValueChanged_UT_Param(KERN, true, true, true, true, false)));

TEST_P(DisplayContent_slot_vScrollValueChanged_UT, DisplayContent_slot_vScrollValueChanged_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_slot_vScrollValueChanged_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    int valuePixel = 0;

    p->m_flag = param.m_flag;
    if (!param.isTreeView) {
        p->m_treeView->deleteLater();
        p->m_treeView = nullptr;
    }
    DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight = param.isTreeViewHeight ? 20 : -1;
    if (param.isLoadData) {
        valuePixel = 190 * DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight;
    } else {
        valuePixel = 5 * DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight;
    }
    if (param.isOutLoad) {
        p->m_limitTag = -1;
    } else {
        p->m_limitTag = (valuePixel / DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight + 25) / 200;
    }
    stub.set(ADDR(LogTreeView, singleRowHeight), DisplayContent_slot_vScrollValueChanged_treeView_singleRowHeight_Func);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), QThreadPool_start);
    stub.set(ADDR(QThread, start), QThread_start);
    if (!param.isLastHeight) {
        p->m_treeViewLastScrollValue = valuePixel;
    } else {
        p->m_treeViewLastScrollValue = -1;
    }
    p->slot_vScrollValueChanged(valuePixel);
    p->deleteLater();
}

class DisplayContent_slot_searchResult_UT_Param
{
public:
    DisplayContent_slot_searchResult_UT_Param(LOG_FLAG iFlag, bool iIsContains, bool iIsSearchEmpty)
        : m_flag(iFlag)
        , isContains(iIsContains)
        , isSearchEmpty(iIsSearchEmpty)
    {
    }
    LOG_FLAG m_flag;
    bool isContains;
    bool isSearchEmpty;
};
bool DisplayContent_slot_searchResult_QString_contains = false;
bool DisplayContent_slot_searchResult_QString_contains_Func(const QString &s, Qt::CaseSensitivity cs)
{
    Q_UNUSED(s)
    Q_UNUSED(cs)
    return DisplayContent_slot_searchResult_QString_contains;
}
class DisplayContent_slot_searchResult_UT : public ::testing::TestWithParam<DisplayContent_slot_searchResult_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_searchResult_UT, ::testing::Values(DisplayContent_slot_searchResult_UT_Param(JOURNAL, true, true), DisplayContent_slot_searchResult_UT_Param(JOURNAL, false, true), DisplayContent_slot_searchResult_UT_Param(JOURNAL, true, false), DisplayContent_slot_searchResult_UT_Param(NONE, true, true), DisplayContent_slot_searchResult_UT_Param(BOOT_KLU, true, true), DisplayContent_slot_searchResult_UT_Param(BOOT_KLU, false, true), DisplayContent_slot_searchResult_UT_Param(BOOT_KLU, true, false), DisplayContent_slot_searchResult_UT_Param(KERN, true, true), DisplayContent_slot_searchResult_UT_Param(KERN, false, true), DisplayContent_slot_searchResult_UT_Param(KERN, true, false), DisplayContent_slot_searchResult_UT_Param(BOOT, true, true), DisplayContent_slot_searchResult_UT_Param(BOOT, false, true), DisplayContent_slot_searchResult_UT_Param(BOOT, true, false), DisplayContent_slot_searchResult_UT_Param(XORG, true, true), DisplayContent_slot_searchResult_UT_Param(XORG, false, true), DisplayContent_slot_searchResult_UT_Param(XORG, true, false), DisplayContent_slot_searchResult_UT_Param(DPKG, true, true), DisplayContent_slot_searchResult_UT_Param(DPKG, false, true), DisplayContent_slot_searchResult_UT_Param(DPKG, true, false), DisplayContent_slot_searchResult_UT_Param(APP, true, true), DisplayContent_slot_searchResult_UT_Param(APP, false, true), DisplayContent_slot_searchResult_UT_Param(APP, true, false), DisplayContent_slot_searchResult_UT_Param(Normal, true, true), DisplayContent_slot_searchResult_UT_Param(Normal, false, true), DisplayContent_slot_searchResult_UT_Param(Normal, true, false), DisplayContent_slot_searchResult_UT_Param(Kwin, true, true), DisplayContent_slot_searchResult_UT_Param(Kwin, false, true), DisplayContent_slot_searchResult_UT_Param(Kwin, true, false)));

TEST_P(DisplayContent_slot_searchResult_UT, DisplayContent_slot_searchResult_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent_slot_searchResult_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = param.m_flag;
    switch (p->m_flag) {
    case JOURNAL: {
        QList<LOG_MSG_JOURNAL> list;
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
        p->m_pLogBackend->jBootListOrigin.append(list);
        break;
    }
    case BOOT_KLU: {
        QList<LOG_MSG_JOURNAL> list;
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
        p->m_pLogBackend->jBootListOrigin.append(list);
        break;
    }
    case KERN: {
        QList<LOG_MSG_JOURNAL> list;
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
        p->m_pLogBackend->kListOrigin.append(list);
        break;
    }
    case BOOT: {
        break;
    }
    case XORG: {
        QList<LOG_MSG_XORG> list;
        LOG_MSG_XORG item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.offset = "3.541";
            list.append(item);
        }
        p->m_pLogBackend->xListOrigin.append(list);
        break;
    }
    case DPKG: {
        QList<LOG_MSG_DPKG> list;
        for (int i = 0; i < 100; ++i) {
            LOG_MSG_DPKG item;
            item.msg = "";
            item.dateTime = "";
            item.action = "";
            list.append(item);
        }
        p->m_pLogBackend->dListOrigin.append(list);
        break;
    }
    case APP: {
        QList<LOG_MSG_APPLICATOIN> list;
        LOG_MSG_APPLICATOIN item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.src = "test_src";
            list.append(item);
        }
        p->m_pLogBackend->appListOrigin.append(list);
        break;
    }
    case Normal: {
        break;
    }
    case Kwin: {
        QList<LOG_MSG_KWIN> list;
        LOG_MSG_KWIN item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            list.append(item);
        }
        p->m_pLogBackend->m_kwinList.append(list);
        break;
    }
    default:
        break;
    }
    DisplayContent_slot_searchResult_QString_contains = param.isContains;
    stub.set((bool (QString::*)(const QString &, Qt::CaseSensitivity) const)ADDR(QString, contains), DisplayContent_slot_searchResult_QString_contains_Func);
    stub.set((void (QThreadPool::*)(QRunnable *, int))ADDR(QThreadPool, start), QThreadPool_start);
    stub.set(ADDR(QThread, start), QThread_start);
    QString searchstr = param.isSearchEmpty ? "" : "testsearchstr";
    p->slot_searchResult(searchstr);
    p->deleteLater();
}

TEST(DisplayContent_slot_getLogtype_UT, DisplayContent_slot_getLogtype_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->slot_getLogtype(0);
    p->deleteLater();
}

class DisplayContent_parseListToModel_DPKG_UT_Param
{
public:
    DisplayContent_parseListToModel_DPKG_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_DPKG_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_DPKG_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_DPKG_UT, ::testing::Values(DisplayContent_parseListToModel_DPKG_UT_Param(true, true), DisplayContent_parseListToModel_DPKG_UT_Param(true, false), DisplayContent_parseListToModel_DPKG_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_DPKG_UT, DisplayContent_parseListToModel_DPKG_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_DPKG_UT_Param param = GetParam();
    QList<LOG_MSG_DPKG> list;
    if (!param.isEmptyList) {
        for (int i = 0; i < 100; ++i) {
            LOG_MSG_DPKG item;
            item.msg = "";
            item.dateTime = "";
            item.action = "";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_BOOT_UT_Param
{
public:
    DisplayContent_parseListToModel_BOOT_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_BOOT_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_BOOT_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_BOOT_UT, ::testing::Values(DisplayContent_parseListToModel_BOOT_UT_Param(true, true), DisplayContent_parseListToModel_BOOT_UT_Param(true, false), DisplayContent_parseListToModel_BOOT_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_BOOT_UT, DisplayContent_parseListToModel_BOOT_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_BOOT_UT_Param param = GetParam();
    QList<LOG_MSG_BOOT> list;

    if (!param.isEmptyList) {
        LOG_MSG_BOOT item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.status = "OK";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_APP_UT_Param
{
public:
    DisplayContent_parseListToModel_APP_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_APP_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_APP_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_APP_UT, ::testing::Values(DisplayContent_parseListToModel_APP_UT_Param(true, true), DisplayContent_parseListToModel_APP_UT_Param(true, false), DisplayContent_parseListToModel_APP_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_APP_UT, DisplayContent_parseListToModel_APP_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_APP_UT_Param param = GetParam();
    QList<LOG_MSG_APPLICATOIN> list;

    if (!param.isEmptyList) {
        LOG_MSG_APPLICATOIN item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.src = "test_src";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_XORG_UT_Param
{
public:
    DisplayContent_parseListToModel_XORG_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_XORG_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_XORG_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_XORG_UT, ::testing::Values(DisplayContent_parseListToModel_XORG_UT_Param(true, true), DisplayContent_parseListToModel_XORG_UT_Param(true, false), DisplayContent_parseListToModel_XORG_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_XORG_UT, DisplayContent_parseListToModel_XORG_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_XORG_UT_Param param = GetParam();
    QList<LOG_MSG_XORG> list;

    if (!param.isEmptyList) {
        LOG_MSG_XORG item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.offset = "3.541";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_NORMAL_UT_Param
{
public:
    DisplayContent_parseListToModel_NORMAL_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_NORMAL_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_NORMAL_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_NORMAL_UT, ::testing::Values(DisplayContent_parseListToModel_NORMAL_UT_Param(true, true), DisplayContent_parseListToModel_NORMAL_UT_Param(true, false), DisplayContent_parseListToModel_NORMAL_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_NORMAL_UT, DisplayContent_parseListToModel_NORMAL_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_NORMAL_UT_Param param = GetParam();
    QList<LOG_MSG_NORMAL> list;

    if (!param.isEmptyList) {
        LOG_MSG_NORMAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.userName = "test_user";
            item.eventType = "Login";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_KWIN_UT_Param
{
public:
    DisplayContent_parseListToModel_KWIN_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_KWIN_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_KWIN_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_KWIN_UT, ::testing::Values(DisplayContent_parseListToModel_KWIN_UT_Param(true, true), DisplayContent_parseListToModel_KWIN_UT_Param(true, false), DisplayContent_parseListToModel_KWIN_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_KWIN_UT, DisplayContent_parseListToModel_KWIN_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_KWIN_UT_Param param = GetParam();
    QList<LOG_MSG_KWIN> list;

    if (!param.isEmptyList) {
        LOG_MSG_KWIN item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_parseListToModel_OOC_UT_Param
{
public:
    DisplayContent_parseListToModel_OOC_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_OOC_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_OOC_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_OOC_UT, ::testing::Values(DisplayContent_parseListToModel_OOC_UT_Param(true, true), DisplayContent_parseListToModel_OOC_UT_Param(true, false), DisplayContent_parseListToModel_OOC_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_OOC_UT, DisplayContent_parseListToModel_OOC_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_OOC_UT_Param param = GetParam();
    QList<LOG_FILE_OTHERORCUSTOM> list;

    if (!param.isEmptyList) {
        LOG_FILE_OTHERORCUSTOM item;
        for (int i = 0; i < 100; ++i) {
            item.name = "name";
            item.path = "path";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_setLoadState_UT_Param
{
public:
    DisplayContent_setLoadState_UT_Param(DisplayContent::LOAD_STATE iLoadState, bool iSpinnerWgtIsHide,
                                         bool iSpinnerWgtKIsHide,
                                         bool iNoResultLabelIsHide,
                                         bool iTreeViewIsHide,
                                         bool iSpinnerWgtIsShowResult,
                                         bool iSpinnerWgtKIsShowResult,
                                         bool iNoResultLabelIsShowResult,
                                         bool iTreeViewIsShowResult)
    {
        m_loadState = iLoadState;
        m_spinnerWgtIsHide = iSpinnerWgtIsHide;
        m_spinnerWgtKIsHide = iSpinnerWgtKIsHide;
        m_noResultLabelIsHide = iNoResultLabelIsHide;
        m_treeViewIsHide = iTreeViewIsHide;
        m_spinnerWgtIsShowResult = iSpinnerWgtIsShowResult;
        m_spinnerWgtKIsShowResult = iSpinnerWgtKIsShowResult;
        m_noResultLabelIsShowResult = iNoResultLabelIsShowResult;
        m_treeViewIsShowResult = iTreeViewIsShowResult;
    }
    DisplayContent::LOAD_STATE m_loadState;
    bool m_spinnerWgtIsHide;
    bool m_spinnerWgtKIsHide;
    bool m_noResultLabelIsHide;
    bool m_treeViewIsHide;
    bool m_spinnerWgtIsShowResult;
    bool m_spinnerWgtKIsShowResult;
    bool m_noResultLabelIsShowResult;
    bool m_treeViewIsShowResult;
};

class DisplayContent_setLoadState_UT : public ::testing::TestWithParam<DisplayContent_setLoadState_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_setLoadState_UT, ::testing::Values(DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_LOADING, true, true, true, true, true, false, false, false), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_COMPLETE, true, true, true, true, false, false, false, true), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_LOADING_K, true, true, true, true, false, true, false, false), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_NO_SEARCH_RESULT, true, true, true, true, false, false, true, true), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_LOADING, false, false, false, false, true, false, false, false), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_COMPLETE, false, false, false, false, false, false, false, true), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_LOADING_K, false, false, false, false, false, true, false, true), DisplayContent_setLoadState_UT_Param(DisplayContent::DATA_NO_SEARCH_RESULT, false, false, false, false, false, false, true, true)));

TEST_P(DisplayContent_setLoadState_UT, DisplayContent_setLoadState_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_setLoadState_UT_Param param = GetParam();

    p->m_spinnerWgt->setHidden(param.m_spinnerWgtIsHide);
    p->m_spinnerWgt_K->setHidden(param.m_spinnerWgtKIsHide);
    p->noResultLabel->setHidden(param.m_noResultLabelIsHide);
    p->m_treeView->setHidden(param.m_treeViewIsHide);

    p->setLoadState(param.m_loadState);
    if (param.m_loadState == DisplayContent::DATA_NO_SEARCH_RESULT) {
        QThread::msleep(60);
        QCoreApplication::processEvents();
    }
    EXPECT_EQ(param.m_spinnerWgtIsShowResult, !p->m_spinnerWgt->isHidden());
    EXPECT_EQ(param.m_spinnerWgtKIsShowResult, !p->m_spinnerWgt_K->isHidden());
    EXPECT_EQ(param.m_noResultLabelIsShowResult, !p->noResultLabel->isHidden());
    EXPECT_EQ(param.m_treeViewIsShowResult, !p->m_treeView->isHidden());
    p->deleteLater();
}

class DisplayContent_onExportResult_UT_Param
{
public:
    DisplayContent_onExportResult_UT_Param(bool iIsSuccess, bool iNeedHide)
    {
        m_isSuccess = iIsSuccess;
        m_NeedHide = iNeedHide;
    }
    bool m_isSuccess;
    bool m_NeedHide;
};

class DisplayContent_onExportResult_UT : public ::testing::TestWithParam<DisplayContent_onExportResult_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_onExportResult_UT, ::testing::Values(DisplayContent_onExportResult_UT_Param(false, true), DisplayContent_onExportResult_UT_Param(true, true), DisplayContent_onExportResult_UT_Param(true, false)));

#include "exportprogressdlg.h"
TEST_P(DisplayContent_onExportResult_UT, DisplayContent_onExportResult_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_onExportResult_UT_Param param = GetParam();
    if (param.m_NeedHide) {
        p->m_exportDlg->show();
    } else {
        p->m_exportDlg->hide();
    }
    p->onExportResult(param.m_isSuccess);
    p->deleteLater();
}

TEST(DisplayContent_onExportFakeCloseDlg_UT, DisplayContent_onExportFakeCloseDlg_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_exportDlg->show();
    p->onExportFakeCloseDlg();
    EXPECT_EQ(p->m_exportDlg->isHidden(), true);
    p->m_exportDlg->hide();
    p->onExportFakeCloseDlg();
    EXPECT_EQ(p->m_exportDlg->isHidden(), true);
    p->deleteLater();
}

TEST(DisplayContent_clearAllFilter_UT, DisplayContent_clearAllFilter_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->m_pLogBackend->clearAllFilter();

    EXPECT_EQ(p->m_pLogBackend->m_bootFilter.searchstr, "");
    EXPECT_EQ(p->m_pLogBackend->m_bootFilter.statusFilter, "");
    EXPECT_EQ(p->m_pLogBackend->m_currentSearchStr.isEmpty(), true);
    EXPECT_EQ(p->m_pLogBackend->m_normalFilter.searchstr, "");
    EXPECT_EQ(p->m_pLogBackend->m_normalFilter.timeFilterEnd, -1);
    EXPECT_EQ(p->m_pLogBackend->m_normalFilter.timeFilterBegin, -1);
    EXPECT_EQ(p->m_pLogBackend->m_normalFilter.eventTypeFilter, 0);
    p->deleteLater();
}

#include <QStandardItemModel>
#include "../application/logapplicationhelper.h"
#include "../application/dbusproxy/dldbushandler.h"
#include "../application/parsethread/parsethreadbase.h"
#include <DDesktopServices>
#include <QCoreApplication>
TEST(DisplayContent_clearAllDatalist_UT, DisplayContent_clearAllDatalist_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    p->clearAllDatas();

    EXPECT_EQ(p->m_pModel->rowCount(), 0);
    EXPECT_EQ(p->m_pModel->columnCount(), 0);
    EXPECT_EQ(p->m_pLogBackend->jList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->jListOrigin.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->dListOrigin.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->xList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->xListOrigin.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->bList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->currentBootList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->kList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->kListOrigin.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->appList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->appListOrigin.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->norList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->nortempList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->m_currentKwinList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->m_kwinList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->jBootList.size(), 0);
    EXPECT_EQ(p->m_pLogBackend->jBootListOrigin.size(), 0);
    p->deleteLater();
}

class DisplayContent_filterBoot_UT_Param
{
public:
    DisplayContent_filterBoot_UT_Param(bool iIsStatusFilerEmpty, bool iIsMsgFilerEmpty)
    {
        m_isStatusFilerEmpty = iIsStatusFilerEmpty;
        m_isMsgFilerEmpty = iIsMsgFilerEmpty;
    }
    bool m_isStatusFilerEmpty;
    bool m_isMsgFilerEmpty;
};

class DisplayContent_filterBoot_UT : public ::testing::TestWithParam<DisplayContent_filterBoot_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_filterBoot_UT, ::testing::Values(DisplayContent_filterBoot_UT_Param(false, false), DisplayContent_filterBoot_UT_Param(true, true), DisplayContent_filterBoot_UT_Param(true, false)));

TEST_P(DisplayContent_filterBoot_UT, DisplayContent_filterBoot_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_filterBoot_UT_Param param = GetParam();
    BOOT_FILTERS filter;
    filter.searchstr = param.m_isMsgFilerEmpty ? "" : "msg";
    filter.statusFilter = param.m_isStatusFilerEmpty ? "" : "OK";
    QList<LOG_MSG_BOOT> list;
    LOG_MSG_BOOT item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.status = "OK";
        list.append(item);
    }
    QList<LOG_MSG_BOOT> rslist = LogBackend::filterBoot(filter, list);

    EXPECT_EQ(rslist.size(), 100);
    p->deleteLater();
}

class DisplayContent_filterNomal_UT_Param
{
public:
    DisplayContent_filterNomal_UT_Param(bool iIsEventTypeFilterEmpty, bool iIsMsgFilerEmpty)
    {
        m_isEventTypeFilterEmpty = iIsEventTypeFilterEmpty;
        m_isMsgFilerEmpty = iIsMsgFilerEmpty;
    }
    bool m_isEventTypeFilterEmpty;
    bool m_isMsgFilerEmpty;
};

class DisplayContent_filterNomal_UT : public ::testing::TestWithParam<DisplayContent_filterNomal_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_filterNomal_UT, ::testing::Values(DisplayContent_filterNomal_UT_Param(false, false), DisplayContent_filterNomal_UT_Param(true, true), DisplayContent_filterNomal_UT_Param(true, false), DisplayContent_filterNomal_UT_Param(false, true)));

TEST_P(DisplayContent_filterNomal_UT, DisplayContent_filterNomal_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_filterNomal_UT_Param param = GetParam();
    NORMAL_FILTERS filter;
    filter.searchstr = param.m_isMsgFilerEmpty ? "" : "msg";
    filter.eventTypeFilter = param.m_isEventTypeFilterEmpty ? -1 : 2;
    QList<LOG_MSG_NORMAL> list;
    LOG_MSG_NORMAL item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.userName = "test_user";
        item.eventType = "Boot";
        list.append(item);
    }

    QList<LOG_MSG_NORMAL> rslist = LogBackend::filterNomal(filter, list);
    int resultCount = (param.m_isEventTypeFilterEmpty && (!param.m_isMsgFilerEmpty)) ? 0 : 100;

    EXPECT_EQ(rslist.size(), resultCount);
    p->deleteLater();
}

TEST(DisplayContent_onExportProgress_UT, DisplayContent_onExportProgress_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->onExportProgress(5, 100);
    p->deleteLater();
}

class DisplayContent_parseListToModel_JOURNAL_UT_Param
{
public:
    DisplayContent_parseListToModel_JOURNAL_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_JOURNAL_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_JOURNAL_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_JOURNAL_UT, ::testing::Values(DisplayContent_parseListToModel_JOURNAL_UT_Param(true, true), DisplayContent_parseListToModel_JOURNAL_UT_Param(true, false), DisplayContent_parseListToModel_JOURNAL_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_JOURNAL_UT, DisplayContent_parseListToModel_JOURNAL_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_JOURNAL_UT_Param param = GetParam();
    QList<LOG_MSG_JOURNAL> list;
    if (!param.isEmptyList) {
        LOG_MSG_JOURNAL item;
        for (int i = 0; i < 100; ++i) {
            item.msg = QString("msg%1").arg(i);
            item.level = "Debug";
            item.daemonId = "1";
            item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            item.hostName = "test_host";
            item.daemonName = "test_daemon";
            list.append(item);
        }
    }

    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

class DisplayContent_getIconByname_UT_Param
{
public:
    DisplayContent_getIconByname_UT_Param(const QString &iKey, const QString &iValue)
        : key(iKey)
        , value(iValue)
    {
    }
    QString key;
    QString value;
};

class DisplayContent_getIconByname_UT : public ::testing::TestWithParam<DisplayContent_getIconByname_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_getIconByname_UT, ::testing::Values(DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Emergency"), "warning2.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Alert"), "warning3.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Critical"), "warning2.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Error"), "wrong.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Warning"), "warning.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Notice"), "warning.svg"), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Info"), ""), DisplayContent_getIconByname_UT_Param(DApplication::translate("Level", "Debug"), ""), DisplayContent_getIconByname_UT_Param("Warning", "warning.svg"), DisplayContent_getIconByname_UT_Param("Debug", ""), DisplayContent_getIconByname_UT_Param("Error", "wrong.svg")));

TEST_P(DisplayContent_getIconByname_UT, DisplayContent_getIconByname_UT)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_getIconByname_UT_Param param = GetParam();
    EXPECT_EQ(p->getIconByname(param.key), param.value);
    p->deleteLater();
}

TEST(DisplayContent_createApplicationTable_UT, DisplayContent_createApplicationTable_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_APPLICATOIN> list;
    LOG_MSG_APPLICATOIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.src = "test_src";
        list.append(item);
    }
    p->createAppTable(list);
    EXPECT_EQ(p->m_limitTag, 0);
    EXPECT_NE(p->m_pModel,nullptr);
    p->deleteLater();
}

class DisplayContent_insertApplicationTable_UT_Param
{
public:
    explicit DisplayContent_insertApplicationTable_UT_Param(bool iIsEndMore)
    {
        m_isEndMore = iIsEndMore;
    }
    bool m_isEndMore;
};

class DisplayContent_insertApplicationTable_UT : public ::testing::TestWithParam<DisplayContent_insertApplicationTable_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_insertApplicationTable_UT, ::testing::Values(DisplayContent_insertApplicationTable_UT_Param(true), DisplayContent_insertApplicationTable_UT_Param(false)));

TEST_P(DisplayContent_insertApplicationTable_UT, DisplayContent_insertApplicationTable_UT_001)
{
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_insertApplicationTable_UT_Param param = GetParam();
    QList<LOG_MSG_APPLICATOIN> list;
    LOG_MSG_APPLICATOIN item;
    for (int i = 0; i < 100; ++i) {
        item.msg = QString("msg%1").arg(i);
        item.level = "Debug";
        item.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        item.src = "test_src";
        list.append(item);
    }
    int end = 0;
    int start = 0;
    if (param.m_isEndMore) {
        qDebug() << "param.m_isEndMore";
        start = 0;
        end = 20;
    } else {
        qDebug() << "param.m_noEndMore";
        start = 20;
        end = 0;
    }
    p->insertApplicationTable(list, start, end);
    EXPECT_NE(p->m_pModel,nullptr)<<"check the status after insertApplicationTable()";
    p->deleteLater();
}

class DisplayContent_slot_refreshClicked_UT_Param
{
public:
    explicit DisplayContent_slot_refreshClicked_UT_Param(int iIndex)
    {
        index = iIndex;
    }
    int index;
};

class DisplayContent_slot_refreshClicked_UT : public ::testing::TestWithParam<DisplayContent_slot_refreshClicked_UT_Param>
{
};

static QString slot_refreshClicked_ModelIndex_data = "";
INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_slot_refreshClicked_UT, ::testing::Values(DisplayContent_slot_refreshClicked_UT_Param(0), DisplayContent_slot_refreshClicked_UT_Param(1), DisplayContent_slot_refreshClicked_UT_Param(2), DisplayContent_slot_refreshClicked_UT_Param(3), DisplayContent_slot_refreshClicked_UT_Param(4), DisplayContent_slot_refreshClicked_UT_Param(5), DisplayContent_slot_refreshClicked_UT_Param(6), DisplayContent_slot_refreshClicked_UT_Param(7), DisplayContent_slot_refreshClicked_UT_Param(8), DisplayContent_slot_refreshClicked_UT_Param(9)));
QVariant slot_refreshClicked_ModelIndex_data_Func(void *obj, int arole)
{
    return QString(slot_refreshClicked_ModelIndex_data);
}
bool slot_refreshClicked_ModelIndex_isValid_Func(void *obj)
{
    return true;
}

TEST_P(DisplayContent_slot_refreshClicked_UT, DisplayContent_slot_refreshClicked_UT_001)
{
    Stub stub;
    DisplayContent_slot_refreshClicked_UT_Param param = GetParam();
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);

    switch (param.index) {
    case 0:
        slot_refreshClicked_ModelIndex_data = JOUR_TREE_DATA;
        break;
    case 1:
        slot_refreshClicked_ModelIndex_data = DPKG_TREE_DATA;
        break;
    case 2:
        slot_refreshClicked_ModelIndex_data = XORG_TREE_DATA;
        break;
    case 3:
        slot_refreshClicked_ModelIndex_data = BOOT_TREE_DATA;
        break;
    case 4:
        slot_refreshClicked_ModelIndex_data = KERN_TREE_DATA;
        break;
    case 5:
        slot_refreshClicked_ModelIndex_data = APP_TREE_DATA;
        break;
    case 6:
        slot_refreshClicked_ModelIndex_data = LAST_TREE_DATA;
        break;
    case 7:
        slot_refreshClicked_ModelIndex_data = KWIN_TREE_DATA;
        break;
    case 8:
        slot_refreshClicked_ModelIndex_data = BOOT_KLU_TREE_DATA;
        break;
    case 9:
        slot_refreshClicked_ModelIndex_data = "";
        break;
    default:
        break;
    }

    stub.set(ADDR(QModelIndex, data), slot_refreshClicked_ModelIndex_data_Func);
    stub.set(ADDR(QModelIndex, isValid), slot_refreshClicked_ModelIndex_isValid_Func);
    stub.set(ADDR(LogFileParser, parseByJournal), LogFileParser_parseByJournal);
    stub.set(ADDR(LogFileParser, parseByJournalBoot), LogFileParser_parseByJournalBoot);
    stub.set(ADDR(LogFileParser, parseByDpkg), LogFileParser_parseByDpkg);
    stub.set(ADDR(LogFileParser, parseByXlog), LogFileParser_parseByXlog);
    stub.set(ADDR(LogFileParser, parseByBoot), LogFileParser_parseByBoot);
    stub.set(ADDR(LogFileParser, parseByKern), LogFileParser_parseByKern);
    stub.set(ADDR(LogFileParser, parseByApp), LogFileParser_parseByApp);
    stub.set(ADDR(LogFileParser, parseByNormal), LogFileParser_parseByNormal);
    stub.set(ADDR(LogFileParser, parseByKwin), LogFileParser_parseByKwin);
    p->slot_refreshClicked(QModelIndex());
    EXPECT_EQ(p->m_curListIdx,QModelIndex())<<"check the status after slot_refreshClicked()";
    p->deleteLater();
}


// ====== Tests for uncovered functions ======

// --- slot_logData ---
TEST(DisplayContent_slot_logData_UT, DisplayContent_slot_logData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = JOURNAL;
    QList<QString> list;
    list << "test1" << "test2";
    p->slot_logData(list, JOURNAL);
    p->deleteLater();
}

TEST(DisplayContent_slot_logData_UT, DisplayContent_slot_logData_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = JOURNAL;
    QList<QString> list;
    p->slot_logData(list, JOURNAL);
    p->deleteLater();
}

TEST(DisplayContent_slot_logData_UT, DisplayContent_slot_logData_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    QList<QString> list;
    list << "test1";
    p->slot_logData(list, JOURNAL);
    p->deleteLater();
}

// --- slot_clearTable ---
TEST(DisplayContent_slot_clearTable_UT, DisplayContent_slot_clearTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = KERN;
    p->slot_clearTable();
    p->deleteLater();
}

TEST(DisplayContent_slot_clearTable_UT, DisplayContent_slot_clearTable_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Kwin;
    p->slot_clearTable();
    p->deleteLater();
}

// --- slot_dnfLevel ---
TEST(DisplayContent_slot_dnfLevel_UT, DisplayContent_slot_dnfLevel_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DisplayContent, generateDnfFile), stub_generateDnfFile);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->slot_dnfLevel(CRITICAL);
    p->deleteLater();
}

// --- slot_getSubmodule ---
TEST(DisplayContent_slot_getSubmodule_UT, DisplayContent_slot_getSubmodule_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, appLogConfig), stub_appLogConfig);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = APP;
    p->slot_getSubmodule(0);
    p->deleteLater();
}

TEST(DisplayContent_slot_getSubmodule_UT, DisplayContent_slot_getSubmodule_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, appLogConfig), stub_appLogConfig);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = APP;
    p->slot_getSubmodule(1);
    p->deleteLater();
}

// --- slot_getAuditType ---
TEST(DisplayContent_slot_getAuditType_UT, DisplayContent_slot_getAuditType_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogBackend, filterAudit), stub_filterAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->slot_getAuditType(1);
    p->deleteLater();
}

// --- slot_parseFinished ---
TEST(DisplayContent_slot_parseFinished_UT, DisplayContent_slot_parseFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DisplayContent, loadSegementPage), stub_loadSegementPage_return0);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = JOURNAL;
    p->slot_parseFinished(JOURNAL, ParseThreadBase::Normal);
    p->deleteLater();
}

TEST(DisplayContent_slot_parseFinished_UT, DisplayContent_slot_parseFinished_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = JOURNAL;
    p->slot_parseFinished(JOURNAL, ParseThreadBase::CancelAuth);
    p->deleteLater();
}

TEST(DisplayContent_slot_parseFinished_UT, DisplayContent_slot_parseFinished_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    p->slot_parseFinished(JOURNAL, ParseThreadBase::Normal);
    p->deleteLater();
}

// --- slot_auditData ---
TEST(DisplayContent_slot_auditData_UT, DisplayContent_slot_auditData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->m_firstLoadPageData = true;
    QList<LOG_MSG_AUDIT> list;
    LOG_MSG_AUDIT item;
    item.eventType = "test";
    item.dateTime = "2026-01-01 00:00:00";
    item.processName = "proc";
    item.status = "ok";
    item.msg = "msg";
    list << item;
    p->slot_auditData(list);
    p->deleteLater();
}

TEST(DisplayContent_slot_auditData_UT, DisplayContent_slot_auditData_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    QList<LOG_MSG_AUDIT> list;
    p->slot_auditData(list);
    p->deleteLater();
}

// --- slot_auditFinished ---
TEST(DisplayContent_slot_auditFinished_UT, DisplayContent_slot_auditFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->slot_auditFinished(false);
    p->deleteLater();
}

TEST(DisplayContent_slot_auditFinished_UT, DisplayContent_slot_auditFinished_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->slot_auditFinished(true);
    QCoreApplication::processEvents(QEventLoop::AllEvents, 200);
    p->deleteLater();
}

TEST(DisplayContent_slot_auditFinished_UT, DisplayContent_slot_auditFinished_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    p->slot_auditFinished(false);
    p->deleteLater();
}

// --- slot_authData ---
TEST(DisplayContent_slot_authData_UT, DisplayContent_slot_authData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->m_firstLoadPageData = true;
    QList<LOG_MSG_AUTH> list;
    LOG_MSG_AUTH item;
    item.dateTime = "2026-01-01 00:00:00";
    item.hostName = "host";
    item.processName = "proc";
    item.msg = "msg";
    list << item;
    p->slot_authData(list);
    p->deleteLater();
}

TEST(DisplayContent_slot_authData_UT, DisplayContent_slot_authData_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    QList<LOG_MSG_AUTH> list;
    p->slot_authData(list);
    p->deleteLater();
}

// --- slot_authFinished ---
TEST(DisplayContent_slot_authFinished_UT, DisplayContent_slot_authFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->slot_authFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_authFinished_UT, DisplayContent_slot_authFinished_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    p->slot_authFinished();
    p->deleteLater();
}

// --- slot_coredumpData ---
TEST(DisplayContent_slot_coredumpData_UT, DisplayContent_slot_coredumpData_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->m_firstLoadPageData = true;
    QList<LOG_MSG_COREDUMP> list;
    LOG_MSG_COREDUMP item;
    item.sig = "SIGSEGV";
    item.dateTime = "2026-01-01 00:00:00";
    item.coreFile = "/tmp/core";
    item.userName = "user";
    item.exe = "/usr/bin/test";
    list << item;
    p->slot_coredumpData(list, false);
    p->deleteLater();
}

TEST(DisplayContent_slot_coredumpData_UT, DisplayContent_slot_coredumpData_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    QList<LOG_MSG_COREDUMP> list;
    p->slot_coredumpData(list, false);
    p->deleteLater();
}

// --- slot_coredumpFinished ---
TEST(DisplayContent_slot_coredumpFinished_UT, DisplayContent_slot_coredumpFinished_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->slot_coredumpFinished();
    p->deleteLater();
}

TEST(DisplayContent_slot_coredumpFinished_UT, DisplayContent_slot_coredumpFinished_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = BOOT;
    p->slot_coredumpFinished();
    p->deleteLater();
}

// --- createAuditTableForm ---
TEST(DisplayContent_createAuditTableForm_UT, DisplayContent_createAuditTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->createAuditTableForm();
    p->deleteLater();
}

// --- createAuthTableForm ---
TEST(DisplayContent_createAuthTableForm_UT, DisplayContent_createAuthTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->createAuthTableForm();
    p->deleteLater();
}

// --- createCoredumpTableForm ---
TEST(DisplayContent_createCoredumpTableForm_UT, DisplayContent_createCoredumpTableForm_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->createCoredumpTableForm();
    p->deleteLater();
}

// --- createAuditTable ---
TEST(DisplayContent_createAuditTable_UT, DisplayContent_createAuditTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUDIT> list;
    LOG_MSG_AUDIT item;
    item.eventType = "test";
    item.dateTime = "2026-01-01 00:00:00";
    item.processName = "proc";
    item.status = "ok";
    item.msg = "msg";
    list << item;
    p->createAuditTable(list);
    p->deleteLater();
}

TEST(DisplayContent_createAuditTable_UT, DisplayContent_createAuditTable_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUDIT> list;
    p->createAuditTable(list);
    p->deleteLater();
}

// --- createAuthTable ---
TEST(DisplayContent_createAuthTable_UT, DisplayContent_createAuthTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUTH> list;
    LOG_MSG_AUTH item;
    item.dateTime = "2026-01-01 00:00:00";
    item.hostName = "host";
    item.processName = "proc";
    item.msg = "msg";
    list << item;
    p->createAuthTable(list);
    p->deleteLater();
}

TEST(DisplayContent_createAuthTable_UT, DisplayContent_createAuthTable_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUTH> list;
    p->createAuthTable(list);
    p->deleteLater();
}

// --- slot_searchResult Auth ---
TEST(DisplayContent_slot_searchResult_Auth_UT, DisplayContent_slot_searchResult_Auth_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->m_pLogBackend->authListOrigin = {{"2025-11-03 17:02:01", "host", "sshd", "Accepted password for user"},
                                         {"2025-11-03 17:03:02", "host", "sudo", "command not found"}};

    p->slot_searchResult("sshd");
    EXPECT_EQ(p->m_pLogBackend->m_authFilter.searchstr, QString("sshd"));
    ASSERT_EQ(p->m_pModel->rowCount(), 1);
    EXPECT_EQ(p->m_pModel->item(0, 2)->text(), QString("sshd"));

    // 清空搜索框后应回退到全部认证日志
    p->slot_searchResult("");
    EXPECT_TRUE(p->m_pLogBackend->m_authFilter.searchstr.isEmpty());
    EXPECT_EQ(p->m_pModel->rowCount(), 2);
    p->deleteLater();
}

// --- createCoredumpTable ---
TEST(DisplayContent_createCoredumpTable_UT, DisplayContent_createCoredumpTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_COREDUMP> list;
    LOG_MSG_COREDUMP item;
    item.sig = "SIGSEGV";
    item.dateTime = "2026-01-01 00:00:00";
    item.coreFile = "/tmp/core";
    item.userName = "user";
    item.exe = "/usr/bin/test";
    list << item;
    p->createCoredumpTable(list);
    p->deleteLater();
}

TEST(DisplayContent_createCoredumpTable_UT, DisplayContent_createCoredumpTable_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_COREDUMP> list;
    p->createCoredumpTable(list);
    p->deleteLater();
}

// --- insertAuditTable ---
TEST(DisplayContent_insertAuditTable_UT, DisplayContent_insertAuditTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUDIT> list;
    LOG_MSG_AUDIT item;
    item.eventType = "test";
    item.dateTime = "2026-01-01 00:00:00";
    list << item;
    p->insertAuditTable(list, 0, 1);
    p->deleteLater();
}

// --- insertAuthTable ---
TEST(DisplayContent_insertAuthTable_UT, DisplayContent_insertAuthTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_AUTH> list;
    LOG_MSG_AUTH item;
    item.dateTime = "2026-01-01 00:00:00";
    list << item;
    p->insertAuthTable(list, 0, 1);
    p->deleteLater();
}

// --- insertCoredumpTable ---
TEST(DisplayContent_insertCoredumpTable_UT, DisplayContent_insertCoredumpTable_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QList<LOG_MSG_COREDUMP> list;
    LOG_MSG_COREDUMP item;
    item.sig = "SIGSEGV";
    item.dateTime = "2026-01-01 00:00:00";
    list << item;
    p->insertCoredumpTable(list, 0, 1);
    p->deleteLater();
}

// --- parseListToModel AUDIT ---
class DisplayContent_parseListToModel_AUDIT_UT_Param
{
public:
    DisplayContent_parseListToModel_AUDIT_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_AUDIT_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_AUDIT_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_AUDIT_UT, ::testing::Values(DisplayContent_parseListToModel_AUDIT_UT_Param(true, true), DisplayContent_parseListToModel_AUDIT_UT_Param(true, false), DisplayContent_parseListToModel_AUDIT_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_AUDIT_UT, DisplayContent_parseListToModel_AUDIT_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_AUDIT_UT_Param param = GetParam();
    QList<LOG_MSG_AUDIT> list;
    if (!param.isEmptyList) {
        for (int i = 0; i < 10; ++i) {
            LOG_MSG_AUDIT item;
            item.eventType = "test";
            item.dateTime = "2026-01-01 00:00:00";
            item.processName = "proc";
            item.status = "ok";
            item.msg = "msg";
            list.append(item);
        }
    }
    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

// --- parseListToModel AUTH ---
class DisplayContent_parseListToModel_AUTH_UT_Param
{
public:
    DisplayContent_parseListToModel_AUTH_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_AUTH_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_AUTH_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_AUTH_UT, ::testing::Values(DisplayContent_parseListToModel_AUTH_UT_Param(true, true), DisplayContent_parseListToModel_AUTH_UT_Param(true, false), DisplayContent_parseListToModel_AUTH_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_AUTH_UT, DisplayContent_parseListToModel_AUTH_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_AUTH_UT_Param param = GetParam();
    QList<LOG_MSG_AUTH> list;
    if (!param.isEmptyList) {
        for (int i = 0; i < 10; ++i) {
            LOG_MSG_AUTH item;
            item.dateTime = "2026-01-01 00:00:00";
            item.hostName = "host";
            item.processName = "proc";
            item.msg = "msg";
            list.append(item);
        }
    }
    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

// --- parseListToModel COREDUMP ---
class DisplayContent_parseListToModel_COREDUMP_UT_Param
{
public:
    DisplayContent_parseListToModel_COREDUMP_UT_Param(bool iIsEmptyList, bool iIsEmptyModel)
    {
        isEmptyList = iIsEmptyList;
        isEmptyModel = iIsEmptyModel;
    }
    bool isEmptyList;
    bool isEmptyModel;
};

class DisplayContent_parseListToModel_COREDUMP_UT : public ::testing::TestWithParam<DisplayContent_parseListToModel_COREDUMP_UT_Param>
{
};

INSTANTIATE_TEST_CASE_P(DisplayContent, DisplayContent_parseListToModel_COREDUMP_UT, ::testing::Values(DisplayContent_parseListToModel_COREDUMP_UT_Param(true, true), DisplayContent_parseListToModel_COREDUMP_UT_Param(true, false), DisplayContent_parseListToModel_COREDUMP_UT_Param(false, false)));

TEST_P(DisplayContent_parseListToModel_COREDUMP_UT, DisplayContent_parseListToModel_COREDUMP_UT)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    DisplayContent_parseListToModel_COREDUMP_UT_Param param = GetParam();
    QList<LOG_MSG_COREDUMP> list;
    if (!param.isEmptyList) {
        for (int i = 0; i < 10; ++i) {
            LOG_MSG_COREDUMP item;
            item.sig = "SIGSEGV";
            item.dateTime = "2026-01-01 00:00:00";
            item.coreFile = "/tmp/core";
            item.userName = "user";
            item.exe = "/usr/bin/test";
            list.append(item);
        }
    }
    p->parseListToModel(list, (param.isEmptyModel ? nullptr : p->m_pModel));
    p->deleteLater();
}

// --- generateOOCLogs ---
TEST(DisplayContent_generateOOCLogs_UT, DisplayContent_generateOOCLogs_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, getOtherLogList), LogApplicationHelper_getCustomLogList_002);
    stub.set(ADDR(LogBackend, filterOOC), stub_filterOOC);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = OtherLog;
    p->generateOOCLogs(DisplayContent::OOC_OTHER);
    p->deleteLater();
}

TEST(DisplayContent_generateOOCLogs_UT, DisplayContent_generateOOCLogs_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, getCustomLogList), LogApplicationHelper_getCustomLogList_002);
    stub.set(ADDR(LogBackend, filterOOC), stub_filterOOC);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = CustomLog;
    p->generateOOCLogs(DisplayContent::OOC_CUSTOM);
    p->deleteLater();
}

// --- generateAuditFile ---
TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(ALL, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(ONE_DAY, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(THREE_DAYS, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_004)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(ONE_WEEK, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_005)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(ONE_MONTH, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_006)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist);
    stub.set(ADDR(LogFileParser, parseByAudit), LogFileParser_parseByAudit);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(THREE_MONTHS, 0);
    p->deleteLater();
}

TEST(DisplayContent_generateAuditFile_UT, DisplayContent_generateAuditFile_UT_007)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DLDBusHandler, isFileExist), stub_isFileExist_false);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Audit;
    p->generateAuditFile(ALL, 0);
    p->deleteLater();
}

// --- generateAuthFile ---
TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(ALL);
    p->deleteLater();
}

TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(ONE_DAY);
    p->deleteLater();
}

TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(THREE_DAYS);
    p->deleteLater();
}

TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_004)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(ONE_WEEK);
    p->deleteLater();
}

TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_005)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(ONE_MONTH);
    p->deleteLater();
}

TEST(DisplayContent_generateAuthFile_UT, DisplayContent_generateAuthFile_UT_006)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(LogApplicationHelper, refreshAuthLogList), stub_refreshAuthLogList);
    stub.set(ADDR(LogFileParser, parseByAuth), LogFileParser_parseByAuth);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = Auth;
    p->generateAuthFile(THREE_MONTHS);
    p->deleteLater();
}

// --- generateCoredumpFile ---
TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_001)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(ALL);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_002)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(ONE_DAY);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_003)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(THREE_DAYS);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_004)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(ONE_WEEK);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_005)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(ONE_MONTH);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_006)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist);
    stub.set(ADDR(LogFileParser, parseByCoredump), LogFileParser_parseByCoredump);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(THREE_MONTHS);
    p->deleteLater();
}

TEST(DisplayContent_generateCoredumpFile_UT, DisplayContent_generateCoredumpFile_UT_007)
{
    Stub stub;
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(Utils, isCoredumpctlExist), stub_isCoredumpctlExist_false);
    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    p->m_flag = COREDUMP;
    p->generateCoredumpFile(ALL);
    p->deleteLater();
}

// --- slot_requestShowRightMenu (COREDUMP branch + lambdas) ---
QString slot_requestShowRightMenu_COREDUMP_data;
QVariant slot_requestShowRightMenu_COREDUMP_data_Func(void *obj, int arole)
{
    Q_UNUSED(obj);
    Q_UNUSED(arole);
    return QVariant(slot_requestShowRightMenu_COREDUMP_data);
}

bool slot_requestShowRightMenu_COREDUMP_isValid_Func(void *obj)
{
    Q_UNUSED(obj);
    return true;
}

TEST(DisplayContent_slot_requestShowRightMenu_UT, DisplayContent_slot_requestShowRightMenu_UT_002)
{
    Stub stub;
    stub.set((QAction * (QMenu::*)(const QPoint &, QAction *)) ADDR(QMenu, exec), stub_menu_exec);
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(QModelIndex, data), slot_requestShowRightMenu_COREDUMP_data_Func);
    stub.set(ADDR(QModelIndex, isValid), slot_requestShowRightMenu_COREDUMP_isValid_Func);
    stub.set((bool(*)(const QString&, const QString&))&DDesktopServices::showFileItem, stub_showFileItem);

    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QPoint point(20, 10);
    p->m_flag = COREDUMP;
    slot_requestShowRightMenu_COREDUMP_data = "normal";
    // Add 5 items so m_pModel->item(index.row(), 4) is valid
    QList<QStandardItem*> items;
    for (int i = 0; i < 5; ++i) {
        items << new QStandardItem();
    }
    items[4]->setData("/tmp/test_core", Qt::UserRole + 2);
    p->m_pModel->appendRow(items);
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->slot_requestShowRightMenu(point);
    // Trigger lambdas to cover DDesktopServices::showFileItem and generateOOCFile
    p->m_act_openForder->trigger();
    p->m_act_refresh->trigger();
    p->deleteLater();
}

TEST(DisplayContent_slot_requestShowRightMenu_UT, DisplayContent_slot_requestShowRightMenu_UT_003)
{
    Stub stub;
    stub.set((QAction * (QMenu::*)(const QPoint &, QAction *)) ADDR(QMenu, exec), stub_menu_exec);
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(QModelIndex, data), slot_requestShowRightMenu_COREDUMP_data_Func);
    stub.set(ADDR(QModelIndex, isValid), slot_requestShowRightMenu_COREDUMP_isValid_Func);

    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QPoint point(20, 10);
    p->m_flag = COREDUMP;
    slot_requestShowRightMenu_COREDUMP_data = "missing";
    QList<QStandardItem*> items;
    for (int i = 0; i < 5; ++i) {
        items << new QStandardItem();
    }
    items[4]->setData("/tmp/test_core", Qt::UserRole + 2);
    p->m_pModel->appendRow(items);
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->slot_requestShowRightMenu(point);
    p->deleteLater();
}

TEST(DisplayContent_slot_requestShowRightMenu_UT, DisplayContent_slot_requestShowRightMenu_UT_004)
{
    Stub stub;
    stub.set((QAction * (QMenu::*)(const QPoint &, QAction *)) ADDR(QMenu, exec), stub_menu_exec);
    stub.set(ADDR(JournalBootWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(journalWork, getReplaceColorStr), stub_getReplaceColorStr_bootwork);
    stub.set(ADDR(DisplayContent, generateOOCFile), stub_generateOOCFile);
    stub.set((bool(*)(const QString&, const QString&))&DDesktopServices::showFileItem, stub_showFileItem);

    DisplayContent *p = new DisplayContent(nullptr);
    EXPECT_NE(p, nullptr);
    QPoint point(20, 10);
    p->m_flag = OtherLog;
    QStandardItem * standItem = new QStandardItem();
    standItem->setData("/tmp/test_path", Qt::UserRole + 2);
    p->m_pModel->appendRow(QList<QStandardItem*>() << standItem << new QStandardItem());
    p->m_treeView->selectionModel()->select(p->m_pModel->index(0, 0), QItemSelectionModel::Rows | QItemSelectionModel::Select);
    p->m_treeView->setCurrentIndex(p->m_pModel->index(0, 0));
    p->slot_requestShowRightMenu(point);
    // Trigger lambdas to cover DDesktopServices::showFileItem and generateOOCFile
    p->m_act_openForder->trigger();
    p->m_act_refresh->trigger();
    p->deleteLater();
}


displaycontent_test::displaycontent_test()
{
}

void displaycontent_test::SetUp()
{

}

void displaycontent_test::TearDown()
{

}
