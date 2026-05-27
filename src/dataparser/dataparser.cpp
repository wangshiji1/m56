#include "dataparser.h"
#include "../utils/logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>
#include <QDateTime>

DataParser::DataParser(QObject *parent)
    : QObject(parent)
{
}

void DataParser::parseData(const QByteArray &data)
{
    m_buffer.append(data);

    int startPos = m_buffer.indexOf('{');
    int endPos = m_buffer.indexOf('}');

    while (startPos != -1 && endPos != -1 && endPos > startPos) {
        QByteArray jsonData = m_buffer.mid(startPos, endPos - startPos + 1);

        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(jsonData, &error);

        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString type = obj.value("type").toString();

            if (type == "sensor_data") {
                parseSensorData(obj);
            } else if (type == "device_info") {
                parseDeviceInfo(obj);
            } else if (type == "config") {
                parseConfigData(obj);
            } else if (type == "firmware_ack") {
                parseFirmwareAck(obj);
            } else if (type == "heartbeat") {
            } else if (!type.isEmpty()) {
                Logger::instance()->debug(tr("收到未知类型数据: %1").arg(type));
            }
        } else if (error.error != QJsonParseError::NoError) {
            Logger::instance()->debug(tr("JSON解析错误: %1, 数据: %2")
                                      .arg(error.errorString())
                                      .arg(QString::fromUtf8(jsonData.left(100))));
        }

        m_buffer = m_buffer.mid(endPos + 1);
        startPos = m_buffer.indexOf('{');
        endPos = m_buffer.indexOf('}');
    }

    if (m_buffer.size() > 102400) {
        Logger::instance()->warning(tr("接收缓冲区溢出，清除数据"));
        m_buffer.clear();
    }
}

void DataParser::parseSensorData(const QJsonObject &obj)
{
    SensorData data;

    data.temperature = obj.value("temperature").toDouble();
    data.humidity = obj.value("humidity").toDouble();
    data.pm1_0 = obj.value("pm1_0").toDouble();
    data.pm2_5 = obj.value("pm2_5").toDouble();
    data.pm10 = obj.value("pm10").toDouble();
    data.co2 = obj.value("co2").toDouble();
    data.tvoc = obj.value("tvoc").toDouble();
    data.formaldehyde = obj.value("formaldehyde").toDouble();
    data.timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    emit sensorDataParsed(data);
}

void DataParser::parseDeviceInfo(const QJsonObject &obj)
{
    DeviceInfo info;

    info.deviceId = obj.value("device_id").toString();
    info.deviceName = obj.value("device_name").toString();
    info.firmwareVersion = obj.value("firmware_version").toString();
    info.hardwareVersion = obj.value("hardware_version").toString();
    info.isOnline = true;

    QString modelStr = obj.value("model").toString();
    if (modelStr == "A1") {
        info.model = DeviceInfo::MODEL_A1;
    } else if (modelStr == "A2") {
        info.model = DeviceInfo::MODEL_A2;
    } else if (modelStr == "B1") {
        info.model = DeviceInfo::MODEL_B1;
    } else {
        info.model = DeviceInfo::MODEL_UNKNOWN;
    }

    emit deviceInfoParsed(info);
}

void DataParser::parseConfigData(const QJsonObject &obj)
{
    DeviceConfig config;

    config.sampleFrequency = obj.value("sample_freq").toInt();
    config.reportAddress = obj.value("report_addr").toString();
    config.reportPort = obj.value("report_port").toInt();
    config.tempThresholdMin = obj.value("temp_min").toDouble();
    config.tempThresholdMax = obj.value("temp_max").toDouble();
    config.humidityThresholdMin = obj.value("humidity_min").toDouble();
    config.humidityThresholdMax = obj.value("humidity_max").toDouble();
    config.pm25Threshold = obj.value("pm25_threshold").toDouble();
    config.co2Threshold = obj.value("co2_threshold").toDouble();

    emit configParsed(config);
}

void DataParser::parseFirmwareAck(const QJsonObject &obj)
{
    bool success = obj.value("success").toBool();
    int progress = obj.value("progress").toInt();

    emit firmwareAckReceived(success, progress);
}
