#ifndef DEVICEINFO_H
#define DEVICEINFO_H

#include <QString>
#include <QMetaType>

struct SensorData {
    double temperature;
    double humidity;
    double pm1_0;
    double pm2_5;
    double pm10;
    double co2;
    double tvoc;
    double formaldehyde;
    QString timestamp;

    SensorData()
        : temperature(0), humidity(0), pm1_0(0), pm2_5(0), pm10(0)
        , co2(0), tvoc(0), formaldehyde(0) {}
};

Q_DECLARE_METATYPE(SensorData)

struct DeviceConfig {
    int sampleFrequency;
    QString reportAddress;
    quint16 reportPort;
    double tempThresholdMin;
    double tempThresholdMax;
    double humidityThresholdMin;
    double humidityThresholdMax;
    double pm25Threshold;
    double co2Threshold;

    DeviceConfig()
        : sampleFrequency(1), reportPort(8080)
        , tempThresholdMin(-10), tempThresholdMax(50)
        , humidityThresholdMin(0), humidityThresholdMax(100)
        , pm25Threshold(75), co2Threshold(1000) {}
};

Q_DECLARE_METATYPE(DeviceConfig)

class DeviceInfo
{
public:
    enum DeviceModel {
        MODEL_A1,
        MODEL_A2,
        MODEL_B1,
        MODEL_UNKNOWN
    };

    DeviceInfo();

    QString deviceId;
    QString deviceName;
    DeviceModel model;
    QString firmwareVersion;
    QString hardwareVersion;
    DeviceConfig config;
    bool isOnline;
};

#endif
