#ifndef COMMUNICATIONBASE_H
#define COMMUNICATIONBASE_H

#include <QObject>
#include <QByteArray>

class CommunicationBase : public QObject
{
    Q_OBJECT
public:
    explicit CommunicationBase(QObject *parent = nullptr);
    virtual ~CommunicationBase();

    virtual bool connect(const QString &address, quint16 portOrBaud) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;
    virtual qint64 sendData(const QByteArray &data) = 0;

signals:
    void dataReceived(const QByteArray &data);
    void connected();
    void disconnected();
    void errorOccurred(const QString &error);
};

#endif
