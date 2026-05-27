#ifndef DEVICEMANAGER_H
#define DEVICEMANAGER_H

#include <QObject>
#include "deviceinfo.h"
#include "../communication/communicationbase.h"
#include "../communication/serialportmanager.h"
#include "../communication/tcpmanager.h"
#include "../dataparser/dataparser.h"

class DeviceManager : public QObject
{
    Q_OBJECT
public:
    explicit DeviceManager(QObject *parent = nullptr);
    ~DeviceManager();

    bool connectSerial(const QString &portName, quint32 baudRate);
    bool connectTcp(const QString &host, quint16 port);
    void disconnect();
    bool isConnected() const;

    void sendCommand(const QString &command);
    void sendFirmwareData(const QByteArray &data);

    DeviceInfo currentDevice() const;

signals:
    void connectionStateChanged(bool connected);
    void deviceInfoReceived(const DeviceInfo &info);
    void sensorDataReceived(const SensorData &data);
    void logMessage(const QString &level, const QString &message);

private slots:
    void onDataReceived(const QByteArray &data);
    void onConnected();
    void onDisconnected();
    void onErrorOccurred(const QString &error);
    void onSensorDataParsed(const SensorData &data);
    void onDeviceInfoParsed(const DeviceInfo &info);

private:
    void connectCommunicationSignals();

    CommunicationBase *m_currentCommunication;
    SerialPortManager *m_serialManager;
    TcpManager *m_tcpManager;
    DataParser *m_dataParser;
    DeviceInfo m_currentDevice;
    bool m_isConnected;
};

#endif
