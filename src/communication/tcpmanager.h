#ifndef TCPMANAGER_H
#define TCPMANAGER_H

#include "communicationbase.h"
#include <QTcpSocket>
#include <QHostAddress>
#include <QTimer>

class TcpManager : public CommunicationBase
{
    Q_OBJECT
public:
    explicit TcpManager(QObject *parent = nullptr);
    ~TcpManager() override;

    bool connect(const QString &host, quint16 port) override;
    void disconnect() override;
    bool isConnected() const override;
    qint64 sendData(const QByteArray &data) override;

    void setHeartbeatEnabled(bool enabled);
    void setReconnectEnabled(bool enabled);

signals:
    void reconnecting();
    void reconnectFailed();

private slots:
    void onReadyRead();
    void onConnected();
    void onDisconnected();
    void onErrorOccurred(QAbstractSocket::SocketError error);
    void onHeartbeatTimeout();
    void onReconnectTimer();

private:
    void startHeartbeat();
    void stopHeartbeat();
    void startReconnect();
    void stopReconnect();
    void processBuffer();

private:
    QTcpSocket *m_socket;
    QTimer *m_heartbeatTimer;
    QTimer *m_reconnectTimer;
    QByteArray m_receiveBuffer;
    QString m_host;
    quint16 m_port;
    bool m_heartbeatEnabled;
    bool m_reconnectEnabled;
    int m_reconnectCount;
    int m_maxReconnectCount;
    bool m_manualDisconnect;
    static const int HEARTBEAT_INTERVAL = 5000;
    static const int RECONNECT_INTERVAL = 3000;
    static const int MAX_RECONNECT_COUNT = 5;
};

#endif
