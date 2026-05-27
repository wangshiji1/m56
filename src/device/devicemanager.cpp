#include "devicemanager.h"
#include "../utils/logger.h"

DeviceManager::DeviceManager(QObject *parent)
    : QObject(parent)
    , m_currentCommunication(nullptr)
    , m_serialManager(new SerialPortManager(this))
    , m_tcpManager(new TcpManager(this))
    , m_dataParser(new DataParser(this))
    , m_isConnected(false)
{
    qRegisterMetaType<SensorData>("SensorData");
    qRegisterMetaType<DeviceInfo>("DeviceInfo");

    connect(m_dataParser, &DataParser::sensorDataParsed,
            this, &DeviceManager::onSensorDataParsed);
    connect(m_dataParser, &DataParser::deviceInfoParsed,
            this, &DeviceManager::onDeviceInfoParsed);
}

DeviceManager::~DeviceManager()
{
    disconnect();
}

bool DeviceManager::connectSerial(const QString &portName, quint32 baudRate)
{
    disconnect();

    m_currentCommunication = m_serialManager;
    connectCommunicationSignals();

    return m_serialManager->connect(portName, baudRate);
}

bool DeviceManager::connectTcp(const QString &host, quint16 port)
{
    disconnect();

    m_currentCommunication = m_tcpManager;
    connectCommunicationSignals();

    return m_tcpManager->connect(host, port);
}

void DeviceManager::disconnect()
{
    if (m_currentCommunication) {
        disconnect(m_currentCommunication, nullptr, this, nullptr);
        m_currentCommunication->disconnect();
        m_currentCommunication = nullptr;
    }
    m_isConnected = false;
}

bool DeviceManager::isConnected() const
{
    return m_isConnected;
}

void DeviceManager::sendCommand(const QString &command)
{
    if (m_currentCommunication && m_isConnected) {
        QByteArray data = command.toUtf8() + "\r\n";
        m_currentCommunication->sendData(data);
        Logger::instance()->debug(tr("发送命令: %1").arg(command));
    }
}

void DeviceManager::sendFirmwareData(const QByteArray &data)
{
    if (m_currentCommunication && m_isConnected) {
        m_currentCommunication->sendData(data);
    }
}

DeviceInfo DeviceManager::currentDevice() const
{
    return m_currentDevice;
}

void DeviceManager::onDataReceived(const QByteArray &data)
{
    m_dataParser->parseData(data);
}

void DeviceManager::onConnected()
{
    m_isConnected = true;
    emit connectionStateChanged(true);
    Logger::instance()->info(tr("设备连接成功"));
}

void DeviceManager::onDisconnected()
{
    m_isConnected = false;
    emit connectionStateChanged(false);
    Logger::instance()->info(tr("设备已断开"));
}

void DeviceManager::onErrorOccurred(const QString &error)
{
    Logger::instance()->error(tr("通信错误: %1").arg(error));
}

void DeviceManager::onSensorDataParsed(const SensorData &data)
{
    emit sensorDataReceived(data);
}

void DeviceManager::onDeviceInfoParsed(const DeviceInfo &info)
{
    m_currentDevice = info;
    emit deviceInfoReceived(info);
}

void DeviceManager::connectCommunicationSignals()
{
    if (!m_currentCommunication) return;

    connect(m_currentCommunication, &CommunicationBase::dataReceived,
            this, &DeviceManager::onDataReceived);
    connect(m_currentCommunication, &CommunicationBase::connected,
            this, &DeviceManager::onConnected);
    connect(m_currentCommunication, &CommunicationBase::disconnected,
            this, &DeviceManager::onDisconnected);
    connect(m_currentCommunication, &CommunicationBase::errorOccurred,
            this, &DeviceManager::onErrorOccurred);
}
