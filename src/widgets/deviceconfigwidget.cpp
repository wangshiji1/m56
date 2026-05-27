#include "deviceconfigwidget.h"
#include "ui_deviceconfigwidget.h"
#include "../utils/logger.h"
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>

DeviceConfigWidget::DeviceConfigWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DeviceConfigWidget)
{
    ui->setupUi(this);
    initUI();
}

DeviceConfigWidget::~DeviceConfigWidget()
{
    delete ui;
}

void DeviceConfigWidget::initUI()
{
    ui->sbSampleFreq->setRange(1, 3600);
    ui->sbSampleFreq->setValue(1);
    ui->sbSampleFreq->setSuffix(tr(" 秒"));

    ui->sbTempMin->setRange(-40, 80);
    ui->sbTempMin->setValue(-10);
    ui->sbTempMin->setSuffix(tr(" ℃"));

    ui->sbTempMax->setRange(-40, 80);
    ui->sbTempMax->setValue(50);
    ui->sbTempMax->setSuffix(tr(" ℃"));

    ui->sbHumidityMin->setRange(0, 100);
    ui->sbHumidityMin->setValue(0);
    ui->sbHumidityMin->setSuffix(tr(" %RH"));

    ui->sbHumidityMax->setRange(0, 100);
    ui->sbHumidityMax->setValue(100);
    ui->sbHumidityMax->setSuffix(tr(" %RH"));

    ui->sbPm25Threshold->setRange(0, 1000);
    ui->sbPm25Threshold->setValue(75);
    ui->sbPm25Threshold->setSuffix(tr(" μg/m³"));

    ui->sbCo2Threshold->setRange(0, 5000);
    ui->sbCo2Threshold->setValue(1000);
    ui->sbCo2Threshold->setSuffix(tr(" ppm"));

    ui->leReportAddress->setText("192.168.1.100");
    ui->leReportPort->setText("8080");

    m_originalConfig = getConfigFromUI();
    m_currentConfig = m_originalConfig;

    connect(ui->btnReadConfig, &QPushButton::clicked, this, &DeviceConfigWidget::onReadConfig);
    connect(ui->btnWriteConfig, &QPushButton::clicked, this, &DeviceConfigWidget::onWriteConfig);
    connect(ui->btnRestore, &QPushButton::clicked, this, &DeviceConfigWidget::onRestoreDefault);
}

void DeviceConfigWidget::onReadConfig()
{
    QJsonObject obj;
    obj["type"] = "read_config";
    QJsonDocument doc(obj);
    emit sendCommand(doc.toJson(QJsonDocument::Compact));
    Logger::instance()->info(tr("读取设备配置"));
}

void DeviceConfigWidget::onWriteConfig()
{
    DeviceConfig config = getConfigFromUI();

    if (ui->sbTempMin->value() >= ui->sbTempMax->value()) {
        QMessageBox::warning(this, tr("警告"), tr("温度最小值不能大于等于最大值"));
        return;
    }
    if (ui->sbHumidityMin->value() >= ui->sbHumidityMax->value()) {
        QMessageBox::warning(this, tr("警告"), tr("湿度最小值不能大于等于最大值"));
        return;
    }

    bool needReboot = checkNetworkParamsChanged();

    QJsonObject obj;
    obj["type"] = "write_config";
    obj["sample_freq"] = config.sampleFrequency;
    obj["report_addr"] = config.reportAddress;
    obj["report_port"] = config.reportPort;
    obj["temp_min"] = config.tempThresholdMin;
    obj["temp_max"] = config.tempThresholdMax;
    obj["humidity_min"] = config.humidityThresholdMin;
    obj["humidity_max"] = config.humidityThresholdMax;
    obj["pm25_threshold"] = config.pm25Threshold;
    obj["co2_threshold"] = config.co2Threshold;

    QJsonDocument doc(obj);
    emit sendCommand(doc.toJson(QJsonDocument::Compact));

    m_originalConfig = config;
    m_currentConfig = config;

    Logger::instance()->info(tr("写入设备配置"));

    if (needReboot) {
        QMessageBox::information(this, tr("配置已发送"),
            tr("配置已发送到设备。\n\n注意：上报服务器地址和端口已修改，需要重启设备才能生效！"));
    } else {
        QMessageBox::information(this, tr("成功"), tr("配置已发送到设备，参数将即时生效。"));
    }
}

void DeviceConfigWidget::onRestoreDefault()
{
    if (QMessageBox::question(this, tr("确认"), tr("确定要恢复默认配置吗？"))
        == QMessageBox::Yes) {
        DeviceConfig defaultConfig;
        setConfigToUI(defaultConfig);
        Logger::instance()->info(tr("恢复默认配置"));
    }
}

DeviceConfig DeviceConfigWidget::getConfigFromUI() const
{
    DeviceConfig config;
    config.sampleFrequency = ui->sbSampleFreq->value();
    config.reportAddress = ui->leReportAddress->text();
    config.reportPort = ui->leReportPort->text().toUShort();
    config.tempThresholdMin = ui->sbTempMin->value();
    config.tempThresholdMax = ui->sbTempMax->value();
    config.humidityThresholdMin = ui->sbHumidityMin->value();
    config.humidityThresholdMax = ui->sbHumidityMax->value();
    config.pm25Threshold = ui->sbPm25Threshold->value();
    config.co2Threshold = ui->sbCo2Threshold->value();
    return config;
}

void DeviceConfigWidget::setConfigToUI(const DeviceConfig &config)
{
    ui->sbSampleFreq->setValue(config.sampleFrequency);
    ui->leReportAddress->setText(config.reportAddress);
    ui->leReportPort->setText(QString::number(config.reportPort));
    ui->sbTempMin->setValue(config.tempThresholdMin);
    ui->sbTempMax->setValue(config.tempThresholdMax);
    ui->sbHumidityMin->setValue(config.humidityThresholdMin);
    ui->sbHumidityMax->setValue(config.humidityThresholdMax);
    ui->sbPm25Threshold->setValue(config.pm25Threshold);
    ui->sbCo2Threshold->setValue(config.co2Threshold);
}

bool DeviceConfigWidget::checkNetworkParamsChanged() const
{
    DeviceConfig current = getConfigFromUI();
    return (current.reportAddress != m_originalConfig.reportAddress)
        || (current.reportPort != m_originalConfig.reportPort);
}
