// SPDX-FileCopyrightText: 2019-2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "logsegementexportthread.h"
#include "utils.h"
#include "dbusproxy/dldbushandler.h"

#include <DApplication>

#include <QDebug>
#include <QFile>
// #include <QTextCodec>
#include <QTextStream>
#include <QTextDocument>
#include <QTextDocumentWriter>
#include <QElapsedTimer>
#include <QStandardPaths>
#include <QProcess>
#include <QLoggingCategory>

#include <malloc.h>
DWIDGET_USE_NAMESPACE

Q_DECLARE_LOGGING_CATEGORY(logApp)

/**
 * @brief LogSegementExportThread::LogSegementExportThread 导出日志线程类构造函数
 * @param parent 父对象
 */
LogSegementExportThread::LogSegementExportThread(QObject *parent)
    :  QObject(parent),
       QRunnable()
{
    qCDebug(logApp) << "Log export thread created";

    setAutoDelete(true);
}
/**
 * @brief LogSegementExportThread::~LogSegementExportThread 析构函数
 */
LogSegementExportThread::~LogSegementExportThread()
{
    qCDebug(logApp) << "LogSegementExportThread destoryed.";
    //释放空闲内存
    malloc_trim(0);
}

void LogSegementExportThread::setParameter(const QString &fileName, const QList<QString> &jList, const QStringList &lables, LOG_FLAG flag)
{
    qCDebug(logApp) << "Setting export parameters, file:" << fileName << "log count:" << jList.count() << "flag:" << flag;

    QMutexLocker locker(&mutex);
    m_fileName = fileName;
    m_logDataList = jList;
    m_flag = flag;
    m_labels = lables;
    m_bForceStop = false;
    if (m_fileName.endsWith(".txt")) {
        qCDebug(logApp) << "Export mode set to TXT";
        m_runMode = Txt;
    } else if (fileName.endsWith(".html")) {
        qCDebug(logApp) << "Export mode set to HTML";
        m_runMode = Html;
    } else if (fileName.endsWith(".doc")) {
        qCDebug(logApp) << "Export mode set to DOC";
        m_runMode = Doc;
        if (!m_pDocWriter) {
            qCDebug(logApp) << "Initializing DOC writer";
            initDoc();
        }
    } else if (fileName.endsWith(".xls")) {
        qCDebug(logApp) << "Export mode set to XLS";
        m_runMode = Xls;
        if (!m_pXlsxWriter) {
            qCDebug(logApp) << "Initializing XLS writer";
            initXls();
        }
    }
    condition.wakeOne();
}

void LogSegementExportThread::initDoc()
{
    qCDebug(logApp) << "Initializing DOC export";
    m_pDocWriter = new DocxWriter;
    m_pDocTable = m_pDocWriter->addTable(1, m_labels.count());
    //往表头中添加表头描述，表头为第一行，数据则在下面
    for (int col = 0; col < m_labels.count(); ++col) {
        m_pDocTable->cell(0, col)->addText(m_labels.at(col));
    }
    qCDebug(logApp) << "DOC writer initialized with" << m_labels.count() << "columns";
}

void LogSegementExportThread::initXls()
{
    qCDebug(logApp) << "Initializing XLS export";
    m_currentXlsRow = 0;
    m_pXlsxWriter = new XlsxWriter;
    m_headerFormat.setFontBold(true);
    for (int col = 0; col < m_labels.count(); ++col) {
        m_pXlsxWriter->write(1, col + 1, m_labels.at(col), m_headerFormat);
    }
    m_currentXlsRow = 1;
    qCDebug(logApp) << "XLS writer initialized with" << m_labels.count() << "columns";
}
bool LogSegementExportThread::isProcessing()
{
    qCDebug(logApp) << "Checking processing status, force stop:" << m_bForceStop;
    return !m_bForceStop;
}

/**
 * @brief LogSegementExportThread::stopImmediately 强制停止前线程获取数据逻辑
 */
void LogSegementExportThread::stopImmediately()
{
    qCDebug(logApp) << "Stopping export thread immediately";
    QMutexLocker locker(&mutex);
    m_bForceStop = true;
    condition.wakeOne();
}

/**
 * @brief LogSegementExportThread::stop 停止前线程获取数据逻辑
 */
void LogSegementExportThread::stop()
{
    qCDebug(logApp) << "Stopping export thread";
    QMutexLocker locker(&mutex);
    m_bStop = true;
    condition.wakeOne();
}

/**
 * @brief LogSegementExportThread::run 线程的run函数，通过配置类型执行相应的导出逻辑
 */
void LogSegementExportThread::run()
{
    qCDebug(logApp) << "threadrun";

    QMutexLocker locker(&mutex);
    while(!m_bForceStop && !m_bStop) {
        if (m_logDataList.isEmpty()) {
            condition.wait(&mutex);
        } else {
            try {
                switch (m_runMode) {
                case Txt: {
                    exportTxt();
                    break;
                }
                case Html:{
                    exportHtml();
                    break;
                }
                case Doc: {
                    exportToDoc();
                    break;
                }
                case Xls: {
                    exportToXls();
                    break;
                }
                default:
                    break;
                }
                emit sigProgress(++m_nCurProcess, m_nTotalProcess);
                m_logDataList.clear();
            } catch (const QString &ErrorStr) {
                // 捕获到异常，导出失败，发出失败信号
                qCWarning(logApp) << "Export Stop" << ErrorStr;
                emit sigResult(false);
                if (ErrorStr != m_forceStopStr) {
                    emit sigError(QString("export error: %1").arg(ErrorStr));
                }
            }
        }
    }

    if (!m_bForceStop) {
        // 保存数据
        switch (m_runMode) {
        case Doc: 
            saveDoc();
            break;
        case Xls:
            closeXls();
            break;
        default:
            break;
        }

        // 进度100%
        emit sigProgress(m_nTotalProcess, m_nTotalProcess);
        // 延时200ms再发送导出成功信号，关闭导出进度框，让100%的进度有时间显示
        Utils::sleep(200);
    }

    emit sigResult(!m_bForceStop);

    if (m_bForceStop) {
        Utils::checkAndDeleteDir(m_fileName);
    }

    m_bForceStop = false;
}

bool LogSegementExportThread::exportTxt()
{
    qCDebug(logApp) << "Starting text export to file:" << m_fileName;

    //判断文件路径是否存在，不存在就返回错误
    QFile fi(m_fileName);
    if (!fi.open(m_bAppendWrite ? (QIODevice::Append | QIODevice::WriteOnly) : QIODevice::WriteOnly)) {
        emit sigError(m_openErroStr);
        return false;
    }

    QTextStream out(&fi);

    for (int i = 0; i < m_logDataList.count(); i++) {
        //导出逻辑启动停止控制，外部把m_forceStopStr置true时停止运行，抛出异常处理
        if (m_bForceStop) {
            fi.close();
            throw  QString(m_forceStopStr);
        }

        int col = 0;
        LOG_MSG_BASE jMsg;
        jMsg.fromJson(m_logDataList[i]);
        if (m_flag == KERN) {
            out << m_labels.value(col++, "") << ":" << jMsg.dateTime << " ";
            out << m_labels.value(col++, "") << ":" << jMsg.hostName << " ";
            out << m_labels.value(col++, "") << ":" << jMsg.daemonName << " ";
            out << m_labels.value(col++, "") << ":" << jMsg.msg << " ";
            out << "\n";
        } else if (m_flag == Kwin) {
            out << m_labels.value(col++, "") << ":" << jMsg.msg << " ";
            out << "\n";
        }
    }

    //设置文件编码为utf8
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    out.setCodec(QTextCodec::codecForName("utf-8"));
#else
    out.setEncoding(QStringConverter::Utf8);
#endif
    fi.close();

    qCDebug(logApp) << "Text export completed successfully";
    return true;
}

bool LogSegementExportThread::exportHtml()
{
    qCDebug(logApp) << "Starting HTML export to file:" << m_fileName;

    QFile html(m_fileName);
    //判断文件路径是否存在，不存在就返回错误
    if (!html.open(m_bAppendWrite ? (QIODevice::Append | QIODevice::WriteOnly) : QIODevice::WriteOnly)) {
        emit sigError(m_openErroStr);
        return false;
    }

    //写网页头
    html.write("<!DOCTYPE html>\n");
    html.write("<html>\n");
    html.write("<body>\n");
    //写入表格标签
    html.write("<table border=\"1\">\n");
    //写入表头
    html.write("<tr>");
    for (int i = 0; i < m_labels.count(); ++i) {
        QString labelInfo = QString("<td>%1</td>").arg(m_labels.value(i));
        html.write(labelInfo.toUtf8().data());
    }
    //写入内容
    //根据字段拼出每行的网页内容
    html.write("</tr>");

    for (int row = 0; row < m_logDataList.count(); ++row) {
        if (m_bForceStop) {
            html.close();
            throw  QString(m_forceStopStr);
        }
        LOG_MSG_BASE jMsg;
        jMsg.fromJson(m_logDataList.at(row));
        htmlEscapeCovert(jMsg.msg);
        html.write("<tr>");
        if (m_flag == KERN) {
            QString info = QString("<td>%1</td>").arg(jMsg.dateTime);
            html.write(info.toUtf8().data());
            info = QString("<td>%1</td>").arg(jMsg.hostName);
            html.write(info.toUtf8().data());
            info = QString("<td>%1</td>").arg(jMsg.daemonName);
            html.write(info.toUtf8().data());
            info = QString("<td>%1</td>").arg(jMsg.msg);
            html.write(info.toUtf8().data());
        } else if (m_flag == Kwin) {
            QString info = QString("<td>%1</td>").arg(jMsg.msg);
            html.write(info.toUtf8().data());
        }
        html.write("</tr>");
    }

    //写入结尾
    html.write("</table>\n");
    html.write("</body>\n");
    html.write("</html>\n");

    html.close();

    qCDebug(logApp) << "HTML export completed successfully";
    return true;
}
bool LogSegementExportThread::exportToDoc()
{
    qCDebug(logApp) << "Starting DOC export to file:" << m_fileName;

    if (!m_pDocWriter || !m_pDocTable)
        return false;

    for (int row = 0; row < m_logDataList.count(); ++row) {
        //导出逻辑启动停止控制，外部把m_forceStopStr置true时停止运行，抛出异常处理
        if (m_bForceStop) {
            throw  QString(m_forceStopStr);
        }
        LOG_MSG_BASE message;
        message.fromJson(m_logDataList.at(row));
        //把数据填入表格单元格中
        QStringList rowValues;
        if (m_flag == KERN) {
            rowValues << message.dateTime << message.hostName << message.daemonName << message.msg;
        } else if (m_flag == Kwin) {
            rowValues << message.msg;
        }
        m_pDocTable->appendRow(rowValues);
    }

    qCDebug(logApp) << "DOC export completed successfully";
    return true;
}

bool LogSegementExportThread::exportToXls()
{
    qCDebug(logApp) << "Starting XLS export to file:" << m_fileName;

    if (!m_pXlsxWriter)
        return false;

    for (int row = 0; row < m_logDataList.count() ; ++row) {
        if (m_bForceStop) {
            throw  QString(m_forceStopStr);
        }
        LOG_MSG_BASE message;
        message.fromJson(m_logDataList.at(row));
        int col = 0;

        if (m_flag == KERN) {
            m_pXlsxWriter->write(int(m_currentXlsRow) + 1, ++col, message.dateTime);
            m_pXlsxWriter->write(int(m_currentXlsRow) + 1, ++col, message.hostName);
            m_pXlsxWriter->write(int(m_currentXlsRow) + 1, ++col, message.daemonName);
            m_pXlsxWriter->write(int(m_currentXlsRow) + 1, ++col, message.msg);
        } else if (m_flag == Kwin) {
            m_pXlsxWriter->write(int(m_currentXlsRow) + 1, ++col, message.msg);
        }

        ++m_currentXlsRow;
    }

    qCDebug(logApp) << "XLS export completed successfully";
    return true;
}

void LogSegementExportThread::htmlEscapeCovert(QString &htmlMsg)
{
    qCDebug(logApp) << "Escaping HTML content";
    //无法对所有转义字符进行转换，对常用转义字符转换
    htmlMsg.replace("<", "&lt", Qt::CaseInsensitive);
    htmlMsg.replace(">", "&gt", Qt::CaseInsensitive);
    htmlMsg.replace("?", "&iexcl", Qt::CaseInsensitive);
    htmlMsg.replace("￥", "&yen", Qt::CaseInsensitive);
    htmlMsg.replace("|", "&brvbar", Qt::CaseInsensitive);
}

void LogSegementExportThread::saveDoc()
{
    qCDebug(logApp) << "Saving DOC export to file:" << m_fileName;
    // initDoc() 未执行时 m_pDocWriter 仍为空指针,直接保存会崩溃
    if (!m_pDocWriter) {
        qCWarning(logApp) << "saveDoc: doc writer not initialized, skip saving";
        return;
    }
    //保存，把拼好的xml写入文件中(QSaveFile 原子写,失败不留半截文件)
    if (!m_pDocWriter->save(m_fileName)) {
        qCWarning(logApp) << "saveDoc: doc save file failed";
        emit sigResult(false);
        emit sigError(QString("export error: save file failed"));
        return;
    }
    delete m_pDocWriter;
    m_pDocWriter = nullptr;
    m_pDocTable = nullptr;
}

void LogSegementExportThread::closeXls()
{
    qCDebug(logApp) << "Closing XLS export";
    // initXls() 未执行时 m_pXlsxWriter 为空指针,直接保存会崩溃
    if (m_pXlsxWriter) {
        if (!m_pXlsxWriter->saveAs(m_fileName)) {
            qCWarning(logApp) << "closeXls: xls save file failed";
            emit sigResult(false);
            emit sigError(QString("export error: save file failed"));
        }
        delete m_pXlsxWriter;
        m_pXlsxWriter = nullptr;
    }
    malloc_trim(0);
}
