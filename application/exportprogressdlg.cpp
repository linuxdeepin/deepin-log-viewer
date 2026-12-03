// SPDX-FileCopyrightText: 2019-2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "exportprogressdlg.h"
#include "structdef.h"
#include <QLoggingCategory>

Q_DECLARE_LOGGING_CATEGORY(logApp)

#include <DLabel>
#include <DApplication>
#include <DFontSizeManager>
#include <DGuiApplicationHelper>
#include <DPaletteHelper>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QAbstractButton>
/**
 * @brief ExportProgressDlg::ExportProgressDlg 构造函数中主要用来初始化界面
 * @param parent 父对象指针
 */
ExportProgressDlg::ExportProgressDlg(DWidget *parent)
    : DDialog(parent)
{
    qCDebug(logApp) << "Export progress dialog initializing...";
    setIcon(QIcon::fromTheme("deepin-log-viewer"));

    DWidget *pWidget = new DWidget(this);
    QVBoxLayout *pVLayout = new QVBoxLayout();

    DLabel *txtLabel = new DLabel(DApplication::translate("ExportDlg", "Exporting...")); //提示信息
    txtLabel->setAlignment(Qt::AlignCenter);
    //设置字号
    DFontSizeManager::instance()->bind(txtLabel, DFontSizeManager::T6);
    DPalette pa = DPaletteHelper::instance()->palette(txtLabel);
    pa.setBrush(DPalette::WindowText, pa.color(DPalette::BrightText));
    txtLabel->setPalette(pa);
    QVBoxLayout *pVLayouttxt = new QVBoxLayout();
    pVLayouttxt->setContentsMargins(0, 0, 0, 10);
    //pVLayouttxt->addSpacing(10);
    pVLayouttxt->addWidget(txtLabel, Qt::AlignHCenter);
    pVLayout->addLayout(pVLayouttxt);
    //进度条设置初始化
    m_pExportProgressBar = new DProgressBar(this);
    m_pExportProgressBar->setTextVisible(false);
    m_pExportProgressBar->setMaximumHeight(8);
    m_pExportProgressBar->setRange(0, 100);
    pVLayout->addWidget(m_pExportProgressBar);
    pVLayout->setContentsMargins(0, 0, 0, 5);
    pWidget->setLayout(pVLayout);

    addContent(pWidget);

    addButton(DApplication::translate("ExportDlg", "Cancel"), false, DDialog::ButtonNormal);
    setModal(true);
}

/**
 * @brief ExportProgressDlg::setProgressBarRange 设置进度条的最大值最小值
 * @param minValue 进度条最小值
 * @param maxValue 进度条最大值
 */
void ExportProgressDlg::setProgressBarRange(int minValue, int maxValue)
{
    // qCDebug(logApp) << "setProgressBarRange called";
    if (m_pExportProgressBar != nullptr) {
        if (maxValue > minValue) {
            // qCDebug(logApp) << QString("Setting progress bar range: %1 to %2").arg(minValue).arg(maxValue);
            m_pExportProgressBar->setRange(minValue, maxValue);
        } else {
            qCWarning(logApp) << "Invalid progress bar range:" << minValue << ">" << maxValue;
        }
    }
}

/**
 * @brief ExportProgressDlg::updateProgressBarValue  给进度条赋值以显示进度
 * @param curValue 当前进度条的值
 */
void ExportProgressDlg::updateProgressBarValue(int curValue)
{
    // qCDebug(logApp) << "ExportProgressDlg::updateProgressBarValue called with value:" << curValue;
    if (m_pExportProgressBar != nullptr) {
        // qCDebug(logApp) << "Updating progress bar value:" << curValue;
        m_pExportProgressBar->setValue(curValue);
        update();
    } else {
        qCWarning(logApp) << "Progress bar is null when trying to update value";
    }
}

/**
 * @brief ExportProgressDlg::showEvent 显示时强制重新布局一次
 * DDialog 在 showEvent 中会按 sizeHint 重新调整窗口尺寸，但复用的对话框内部布局仍保留着
 * 上次显示时的尺寸缓存，导致再次弹出时内容区只占窗口左半部分(进度条和按钮被压窄)。
 * 这里主动让布局失效并重新计算，使内容区始终铺满整个对话框。
 * @param event 显示事件
 */
void ExportProgressDlg::showEvent(QShowEvent *event)
{
    DDialog::showEvent(event);

    if (QLayout *pLayout = layout()) {
        pLayout->invalidate();
        pLayout->activate();
    }
}

/**
 * @brief ExportProgressDlg::hideEvent 隐藏时清空进度条进度并发出取消信号
 * @param event 隐藏事件
 */
void ExportProgressDlg::closeEvent(QCloseEvent *event)
{
    Q_UNUSED(event)
    qCDebug(logApp) << "Export progress dialog closing, resetting progress bar";
    m_pExportProgressBar->setValue(m_pExportProgressBar->minimum());
    emit sigCloseBtnClicked();
}
