#include "batchconfigwidget.h"
#include "ui_batchconfigwidget.h"
#include "../utils/logger.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>

BatchConfigWidget::BatchConfigWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BatchConfigWidget)
{
    ui->setupUi(this);
    initUI();
}

BatchConfigWidget::~BatchConfigWidget()
{
    delete ui;
}

void BatchConfigWidget::initUI()
{
    ui->listWidget->setSelectionMode(QAbstractItemView::MultiSelection);

    ui->cmbSampleRate->addItem("1秒", 1);
    ui->cmbSampleRate->addItem("5秒", 5);
    ui->cmbSampleRate->addItem("10秒", 10);
    ui->cmbSampleRate->addItem("30秒", 30);
    ui->cmbSampleRate->addItem("60秒", 60);
    ui->cmbSampleRate->setCurrentIndex(2);

    connect(ui->btnSelectAll, &QPushButton::clicked, this, &BatchConfigWidget::onSelectAllClicked);
    connect(ui->btnDeselectAll, &QPushButton::clicked, this, &BatchConfigWidget::onDeselectAllClicked);
    connect(ui->btnApply, &QPushButton::clicked, this, &BatchConfigWidget::onApplyConfigClicked);
    connect(ui->btnLoadTemplate, &QPushButton::clicked, this, &BatchConfigWidget::onLoadTemplateClicked);
    connect(ui->btnSaveTemplate, &QPushButton::clicked, this, &BatchConfigWidget::onSaveTemplateClicked);
    connect(ui->listWidget, &QListWidget::itemSelectionChanged,
            this, &BatchConfigWidget::onDeviceSelectionChanged);

    onDeviceSelectionChanged();
}

void BatchConfigWidget::setDeviceList(const QList<DeviceInfo> &devices)
{
    m_deviceList = devices;
    ui->listWidget->clear();

    for (const DeviceInfo &device : devices) {
        QListWidgetItem *item = new QListWidgetItem(
            QString("%1 (%2) - %3")
                .arg(device.deviceName)
                .arg(device.deviceId)
                .arg(device.isOnline ? "在线" : "离线"),
            ui->listWidget
        );
        item->setData(Qt::UserRole, device.deviceId);
        item->setForeground(device.isOnline ? Qt::darkGreen : Qt::gray);
    }

    ui->lblDeviceCount->setText(tr("设备总数: %1 台").arg(devices.size()));
    onDeviceSelectionChanged();
}

void BatchConfigWidget::onSelectAllClicked()
{
    ui->listWidget->selectAll();
}

void BatchConfigWidget::onDeselectAllClicked()
{
    ui->listWidget->clearSelection();
}

void BatchConfigWidget::onDeviceSelectionChanged()
{
    int selectedCount = ui->listWidget->selectedItems().size();
    ui->lblSelectedCount->setText(tr("已选择: %1 台").arg(selectedCount));
    ui->btnApply->setEnabled(selectedCount > 0);
}

void BatchConfigWidget::onApplyConfigClicked()
{
    QStringList deviceIds = getSelectedDeviceIds();
    if (deviceIds.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请至少选择一台设备"));
        return;
    }

    DeviceConfig config = getConfigFromUI();

    QString message = tr("确认将配置应用到 %1 台设备吗？\n\n").arg(deviceIds.size());
    message += tr("采样频率: %1 秒\n").arg(config.sampleRate);
    message += tr("温度报警阈值: %1℃\n").arg(config.tempThreshold);
    message += tr("湿度报警阈值: %1%RH\n").arg(config.humidityThreshold);
    message += tr("PM2.5报警阈值: %1 μg/m³\n").arg(config.pm25Threshold);
    message += tr("CO2报警阈值: %1 ppm").arg(config.co2Threshold);

    if (ui->chkServerConfig->isChecked()) {
        message += tr("\n\n⚠ 服务器配置需要设备重启才能生效！");
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this, tr("批量配置确认"), message,
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        emit batchConfigApplied(deviceIds, config);
        Logger::instance()->info(tr("批量配置已应用到 %1 台设备").arg(deviceIds.size()));
        QMessageBox::information(this, tr("成功"), tr("批量配置命令已发送"));
    }
}

void BatchConfigWidget::onLoadTemplateClicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this, tr("加载配置模板"), QString(),
        tr("配置模板文件 (*.json)")
    );

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("错误"), tr("无法打开文件"));
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        QMessageBox::warning(this, tr("错误"), tr("配置文件格式错误"));
        return;
    }

    QJsonObject obj = doc.object();
    DeviceConfig config;
    config.sampleRate = obj["sampleRate"].toInt(10);
    config.tempThreshold = obj["tempThreshold"].toDouble(35.0);
    config.humidityThreshold = obj["humidityThreshold"].toDouble(80.0);
    config.pm25Threshold = obj["pm25Threshold"].toInt(75);
    config.co2Threshold = obj["co2Threshold"].toInt(1000);
    config.serverAddress = obj["serverAddress"].toString("192.168.1.100");
    config.serverPort = obj["serverPort"].toInt(8080);

    loadConfigToUI(config);
    Logger::instance()->info(tr("配置模板已加载: %1").arg(fileName));
    QMessageBox::information(this, tr("成功"), tr("配置模板已加载"));
}

void BatchConfigWidget::onSaveTemplateClicked()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, tr("保存配置模板"),
        tr("config_template.json"),
        tr("配置模板文件 (*.json)")
    );

    if (fileName.isEmpty()) return;

    DeviceConfig config = getConfigFromUI();
    QJsonObject obj;
    obj["sampleRate"] = config.sampleRate;
    obj["tempThreshold"] = config.tempThreshold;
    obj["humidityThreshold"] = config.humidityThreshold;
    obj["pm25Threshold"] = config.pm25Threshold;
    obj["co2Threshold"] = config.co2Threshold;
    obj["serverAddress"] = config.serverAddress;
    obj["serverPort"] = config.serverPort;

    QJsonDocument doc(obj);
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("错误"), tr("无法保存文件"));
        return;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    Logger::instance()->info(tr("配置模板已保存: %1").arg(fileName));
    QMessageBox::information(this, tr("成功"), tr("配置模板已保存"));
}

void BatchConfigWidget::loadConfigToUI(const DeviceConfig &config)
{
    int index = ui->cmbSampleRate->findData(config.sampleRate);
    if (index >= 0) {
        ui->cmbSampleRate->setCurrentIndex(index);
    }

    ui->spnTempThreshold->setValue(config.tempThreshold);
    ui->spnHumidityThreshold->setValue(config.humidityThreshold);
    ui->spnPm25Threshold->setValue(config.pm25Threshold);
    ui->spnCo2Threshold->setValue(config.co2Threshold);

    ui->leServerAddress->setText(config.serverAddress);
    ui->spnServerPort->setValue(config.serverPort);
}

DeviceConfig BatchConfigWidget::getConfigFromUI() const
{
    DeviceConfig config;
    config.sampleRate = ui->cmbSampleRate->currentData().toInt();
    config.tempThreshold = ui->spnTempThreshold->value();
    config.humidityThreshold = ui->spnHumidityThreshold->value();
    config.pm25Threshold = ui->spnPm25Threshold->value();
    config.co2Threshold = ui->spnCo2Threshold->value();

    if (ui->chkServerConfig->isChecked()) {
        config.serverAddress = ui->leServerAddress->text();
        config.serverPort = ui->spnServerPort->value();
    }

    return config;
}

QStringList BatchConfigWidget::getSelectedDeviceIds() const
{
    QStringList ids;
    for (QListWidgetItem *item : ui->listWidget->selectedItems()) {
        ids.append(item->data(Qt::UserRole).toString());
    }
    return ids;
}
