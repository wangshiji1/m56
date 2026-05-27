#ifndef SERIALPORTMANAGER_H
#define SERIALPORTMANAGER_H

#include "communicationbase.h"
#include <QSerialPort>
#include <QSerialPortInfo>

class SerialPortManager : public CommunicationBase
{
    Q_OBJECT
public:
    explicit SerialPortManager(QObject *parent = nullptr);
    ~SerialPortManager() override;

    bool connect(const QString &portName, quint16 baudRate) override;
    void disconnect() override;
    bool isConnected() const override;
    qint64 sendData(const QByteArray &data) override;

    static QList<QSerialPortInfo> availablePorts();

private slots:
    void onReadyRead();
    void onErrorOccurred(QSerialPort::SerialPortError error);

private:
    QSerialPort *m_serialPort;
};

#endif
