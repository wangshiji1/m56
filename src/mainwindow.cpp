#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "utils/logger.h"
#include <QMessageBox>
#include <QSerialPortInfo>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_deviceManager(new DeviceManager(this))
    , m_dataDisplayWidget(new DataDisplayWidget(this))
    , m_deviceConfigWidget(new DeviceConfigWidget(this))
    , m_firmwareUpdateWidget(new FirmwareUpdateWidget(this))
    , m_logWidget(new LogWidget(this))
    , m_chartWidget(new ChartWidget(this))
    , m_batchConfigWidget(new BatchConfigWidget(this))
    , m_faultCodeLookupWidget(new FaultCodeLookupWidget(this))
    , m_connectionStatusLabel(new QLabel(tr("未连接"), this))
{
    ui->setupUi(this);
    initUI();
    initConnections();
    onRefreshPorts();

    Logger::instance()->info(tr("环境监测仪调试工具启动"));
}

MainWindow::~MainWindow()
{
    if (m_deviceManager->isConnected()) {
        m_deviceManager->disconnect();
    }
    delete ui;
}

void MainWindow::initUI()
{
    setWindowTitle(tr("环境监测仪调试工具 v1.0.0"));
    resize(1200, 800);

    ui->tabWidget->addTab(m_dataDisplayWidget, tr("数据监测"));
    ui->tabWidget->addTab(m_chartWidget, tr("实时曲线"));
    ui->tabWidget->addTab(m_deviceConfigWidget, tr("参数配置"));
    ui->tabWidget->addTab(m_batchConfigWidget, tr("批量配置"));
    ui->tabWidget->addTab(m_firmwareUpdateWidget, tr("固件升级"));
    ui->tabWidget->addTab(m_faultCodeLookupWidget, tr("故障查询"));
    ui->tabWidget->addTab(m_logWidget, tr("运行日志"));

    ui->toolBar->addWidget(m_connectionStatusLabel);
    m_connectionStatusLabel->setStyleSheet("color: red; font-weight: bold; padding: 5px;");

    ui->cmbBaudRate->addItems({"9600", "19200", "38400", "57600", "115200"});
    ui->cmbBaudRate->setCurrentText("115200");

    ui->leTcpPort->setText("8080");
}

void MainWindow::initConnections()
{
    connect(ui->btnConnect, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(ui->btnDisconnect, &QPushButton::clicked, this, &MainWindow::onDisconnectClicked);
    connect(ui->btnRefreshPorts, &QPushButton::clicked, this, &MainWindow::onRefreshPorts);

    connect(m_deviceManager, &DeviceManager::connectionStateChanged,
            this, &MainWindow::onConnectionStateChanged);
    connect(m_deviceManager, &DeviceManager::deviceInfoReceived,
            this, &MainWindow::onDeviceInfoReceived);
    connect(m_deviceManager, &DeviceManager::sensorDataReceived,
            m_dataDisplayWidget, &DataDisplayWidget::onSensorDataReceived);
    connect(m_deviceManager, &DeviceManager::sensorDataReceived,
            m_chartWidget, &ChartWidget::onSensorDataReceived);
    connect(m_deviceManager, &DeviceManager::logMessage,
            m_logWidget, &LogWidget::appendLog);

    connect(m_deviceConfigWidget, &DeviceConfigWidget::sendCommand,
            m_deviceManager, &DeviceManager::sendCommand);
    connect(m_firmwareUpdateWidget, &FirmwareUpdateWidget::sendFirmwareData,
            m_deviceManager, &DeviceManager::sendFirmwareData);
}

void MainWindow::onConnectClicked()
{
    QString connectionType = ui->cmbConnectionType->currentText();

    if (connectionType == tr("有线(串口)")) {
        QString portName = ui->cmbPort->currentText();
        if (portName.isEmpty()) {
            QMessageBox::warning(this, tr("警告"), tr("请选择串口"));
            return;
        }
        m_deviceManager->connectSerial(portName, ui->cmbBaudRate->currentText().toInt());
    } else {
        QString host = ui->leTcpHost->text();
        if (host.isEmpty()) {
            QMessageBox::warning(this, tr("警告"), tr("请输入服务器地址"));
            return;
        }
        m_deviceManager->connectTcp(host, ui->leTcpPort->text().toUShort());
    }
}

void MainWindow::onDisconnectClicked()
{
    m_deviceManager->disconnect();
}

void MainWindow::onConnectionStateChanged(bool connected)
{
    updateConnectionUI(connected);
    if (connected) {
        m_connectionStatusLabel->setText(tr("已连接"));
        m_connectionStatusLabel->setStyleSheet("color: green; font-weight: bold; padding: 5px;");
        Logger::instance()->info(tr("设备连接成功"));
    } else {
        m_connectionStatusLabel->setText(tr("未连接"));
        m_connectionStatusLabel->setStyleSheet("color: red; font-weight: bold; padding: 5px;");
        Logger::instance()->info(tr("设备已断开"));
    }
}

void MainWindow::onDeviceInfoReceived(const DeviceInfo &info)
{
    Logger::instance()->info(tr("设备信息: %1, 固件版本: %2").arg(info.deviceName).arg(info.firmwareVersion));
}

void MainWindow::onRefreshPorts()
{
    ui->cmbPort->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const auto &port : ports) {
        ui->cmbPort->addItem(port.portName());
    }
}

void MainWindow::updateConnectionUI(bool connected)
{
    ui->btnConnect->setEnabled(!connected);
    ui->btnDisconnect->setEnabled(connected);
    ui->cmbConnectionType->setEnabled(!connected);
    ui->cmbPort->setEnabled(!connected);
    ui->cmbBaudRate->setEnabled(!connected);
    ui->leTcpHost->setEnabled(!connected);
    ui->leTcpPort->setEnabled(!connected);
}
