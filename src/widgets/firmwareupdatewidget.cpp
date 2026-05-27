#include "firmwareupdatewidget.h"
#include "ui_firmwareupdatewidget.h"
#include "../utils/logger.h"
#include "../utils/helper.h"
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QDir>
#include <QTimer>

FirmwareUpdateWidget::FirmwareUpdateWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FirmwareUpdateWidget)
    , m_currentPacketIndex(0)
    , m_totalPackets(0)
    , m_isUpdating(false)
    , m_updateTimer(new QTimer(this))
{
    ui->setupUi(this);
    initUI();
}

FirmwareUpdateWidget::~FirmwareUpdateWidget()
{
    if (m_updateTimer->isActive()) {
        m_updateTimer->stop();
    }
    delete ui;
}

void FirmwareUpdateWidget::initUI()
{
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    ui->btnStartUpdate->setEnabled(false);

    m_updateTimer->setInterval(5000);
    connect(m_updateTimer, &QTimer::timeout, this, &FirmwareUpdateWidget::onUpdateTimeout);

    connect(ui->btnSelectFile, &QPushButton::clicked, this, &FirmwareUpdateWidget::onSelectFile);
    connect(ui->btnStartUpdate, &QPushButton::clicked, this, &FirmwareUpdateWidget::onStartUpdate);
    connect(ui->btnCancel, &QPushButton::clicked, this, &FirmwareUpdateWidget::onCancelUpdate);
}

void FirmwareUpdateWidget::onSelectFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("选择固件文件"),
        QDir::homePath(), tr("固件文件 (*.bin *.hex *.fw)"));

    if (!fileName.isEmpty()) {
        if (verifyFirmwareFile(fileName)) {
            m_firmwarePath = fileName;
            ui->leFirmwarePath->setText(fileName);
            ui->btnStartUpdate->setEnabled(true);

            QFileInfo fileInfo(fileName);
            ui->lblFileSize->setText(Helper::formatDataSize(fileInfo.size()));
            ui->lblFileChecksum->setText(Helper::generateChecksum(m_firmwareData).left(16) + "...");

            Logger::instance()->info(tr("已选择固件文件: %1").arg(fileName));
        }
    }
}

bool FirmwareUpdateWidget::verifyFirmwareFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("错误"), tr("无法打开固件文件"));
        return false;
    }

    m_firmwareData = file.readAll();
    file.close();

    if (m_firmwareData.isEmpty()) {
        QMessageBox::warning(this, tr("错误"), tr("固件文件为空"));
        return false;
    }

    return true;
}

void FirmwareUpdateWidget::onStartUpdate()
{
    if (m_firmwareData.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请先选择固件文件"));
        return;
    }

    if (QMessageBox::question(this, tr("确认"),
        tr("确定要开始固件升级吗？\n升级过程中请勿断开连接！"))
        != QMessageBox::Yes) {
        return;
    }

    startFirmwareTransfer();
}

void FirmwareUpdateWidget::startFirmwareTransfer()
{
    m_isUpdating = true;
    m_currentPacketIndex = 0;
    m_totalPackets = (m_firmwareData.size() + PACKET_SIZE - 1) / PACKET_SIZE;

    ui->progressBar->setValue(0);
    ui->lblStatus->setText(tr("正在升级..."));
    ui->btnSelectFile->setEnabled(false);
    ui->btnStartUpdate->setEnabled(false);
    ui->btnCancel->setEnabled(true);

    m_updateTimer->start();
    sendNextPacket();

    Logger::instance()->info(tr("开始固件升级，总大小: %1 字节，共 %2 包")
                             .arg(m_firmwareData.size()).arg(m_totalPackets));
}

void FirmwareUpdateWidget::sendNextPacket()
{
    if (!m_isUpdating) return;

    if (m_currentPacketIndex >= m_totalPackets) {
        m_isUpdating = false;
        m_updateTimer->stop();
        ui->progressBar->setValue(100);
        ui->lblStatus->setText(tr("升级完成"));
        ui->btnSelectFile->setEnabled(true);
        ui->btnStartUpdate->setEnabled(true);
        ui->btnCancel->setEnabled(false);
        QMessageBox::information(this, tr("成功"), tr("固件升级完成！"));
        Logger::instance()->info(tr("固件升级完成"));
        return;
    }

    int offset = m_currentPacketIndex * PACKET_SIZE;
    int size = qMin(PACKET_SIZE, m_firmwareData.size() - offset);
    QByteArray packet = m_firmwareData.mid(offset, size);

    emit sendFirmwareData(packet);

    m_currentPacketIndex++;
    int progress = (m_currentPacketIndex * 100) / m_totalPackets;
    ui->progressBar->setValue(progress);
    ui->lblStatus->setText(tr("升级中... %1/%2").arg(m_currentPacketIndex).arg(m_totalPackets));

    QTimer::singleShot(50, this, &FirmwareUpdateWidget::sendNextPacket);
}

void FirmwareUpdateWidget::onCancelUpdate()
{
    if (QMessageBox::question(this, tr("确认"), tr("确定要取消升级吗？"))
        == QMessageBox::Yes) {
        m_isUpdating = false;
        m_updateTimer->stop();
        ui->lblStatus->setText(tr("已取消"));
        ui->btnSelectFile->setEnabled(true);
        ui->btnStartUpdate->setEnabled(true);
        ui->btnCancel->setEnabled(false);
        Logger::instance()->info(tr("固件升级已取消"));
    }
}

void FirmwareUpdateWidget::onUpdateTimeout()
{
    if (m_isUpdating) {
        QMessageBox::warning(this, tr("超时"), tr("升级超时，请检查连接"));
        m_isUpdating = false;
        m_updateTimer->stop();
        ui->lblStatus->setText(tr("升级失败"));
        ui->btnSelectFile->setEnabled(true);
        ui->btnStartUpdate->setEnabled(true);
        ui->btnCancel->setEnabled(false);
    }
}

void FirmwareUpdateWidget::onFirmwareAck(bool success, int progress)
{
    Q_UNUSED(success)
    Q_UNUSED(progress)
    if (success) {
        m_updateTimer->start();
    }
}
