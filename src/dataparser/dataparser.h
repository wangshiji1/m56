#ifndef DATAPARSER_H
#define DATAPARSER_H

#include <QObject>
#include <QByteArray>
#include <QJsonObject>
#include "../device/deviceinfo.h"

class DataParser : public QObject
{
    Q_OBJECT
public:
    explicit DataParser(QObject *parent = nullptr);

    void parseData(const QByteArray &data);

signals:
    void sensorDataParsed(const SensorData &data);
    void deviceInfoParsed(const DeviceInfo &info);
    void configParsed(const DeviceConfig &config);
    void logMessage(const QString &level, const QString &message);
    void firmwareAckReceived(bool success, int progress);

private:
    void parseSensorData(const QJsonObject &obj);
    void parseDeviceInfo(const QJsonObject &obj);
    void parseConfigData(const QJsonObject &obj);
    void parseFirmwareAck(const QJsonObject &obj);

    QByteArray m_buffer;
};

#endif
