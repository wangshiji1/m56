#include "serialportmanager.h"
#include "../utils/logger.h"

SerialPortManager::SerialPortManager(QObject *parent)
    : CommunicationBase(parent)
    , m_serialPort(new QSerialPort(this))
{
    connect(m_serialPort, &QSerialPort::readyRead, this, &SerialPortManager::onReadyRead);
    connect(m_serialPort, &QSerialPort::errorOccurred, this, &SerialPortManager::onErrorOccurred);
}

SerialPortManager::~SerialPortManager()
{
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
    }
}

bool SerialPortManager::connect(const QString &portName, quint16 baudRate)
{
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
    }

    m_serialPort->setPortName(portName);
    m_serialPort->setBaudRate(baudRate);
    m_serialPort->setDataBits(QSerialPort::Data8);
    m_serialPort->setParity(QSerialPort::NoParity);
    m_serialPort->setStopBits(QSerialPort::OneStop);
    m_serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if (m_serialPort->open(QIODevice::ReadWrite)) {
        Logger::instance()->info(tr("串口打开成功: %1, 波特率: %2").arg(portName).arg(baudRate));
        emit connected();
        return true;
    } else {
        Logger::instance()->error(tr("串口打开失败: %1").arg(m_serialPort->errorString()));
        emit errorOccurred(m_serialPort->errorString());
        return false;
    }
}

void SerialPortManager::disconnect()
{
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
        emit disconnected();
        Logger::instance()->info(tr("串口已关闭"));
    }
}

bool SerialPortManager::isConnected() const
{
    return m_serialPort->isOpen();
}

qint64 SerialPortManager::sendData(const QByteArray &data)
{
    if (!m_serialPort->isOpen()) {
        return -1;
    }
    return m_serialPort->write(data);
}

QList<QSerialPortInfo> SerialPortManager::availablePorts()
{
    return QSerialPortInfo::availablePorts();
}

void SerialPortManager::onReadyRead()
{
    QByteArray data = m_serialPort->readAll();
    emit dataReceived(data);
}

void SerialPortManager::onErrorOccurred(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError) {
        emit errorOccurred(m_serialPort->errorString());
        Logger::instance()->error(tr("串口错误: %1").arg(m_serialPort->errorString()));
    }
}
