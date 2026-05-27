#include "tcpmanager.h"
#include "../utils/logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>

TcpManager::TcpManager(QObject *parent)
    : CommunicationBase(parent)
    , m_socket(new QTcpSocket(this))
    , m_heartbeatTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
    , m_port(0)
    , m_heartbeatEnabled(true)
    , m_reconnectEnabled(true)
    , m_reconnectCount(0)
    , m_maxReconnectCount(MAX_RECONNECT_COUNT)
    , m_manualDisconnect(false)
{
    connect(m_socket, &QTcpSocket::readyRead, this, &TcpManager::onReadyRead);
    connect(m_socket, &QTcpSocket::connected, this, &TcpManager::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &TcpManager::onDisconnected);
    connect(m_socket, &QTcpSocket::errorOccurred, this, &TcpManager::onErrorOccurred);
    connect(m_socket, &QTcpSocket::bytesWritten, this, [](qint64 bytes) {
        Q_UNUSED(bytes)
    });

    m_heartbeatTimer->setInterval(HEARTBEAT_INTERVAL);
    m_reconnectTimer->setInterval(RECONNECT_INTERVAL);

    connect(m_heartbeatTimer, &QTimer::timeout, this, &TcpManager::onHeartbeatTimeout);
    connect(m_reconnectTimer, &QTimer::timeout, this, &TcpManager::onReconnectTimer);

    m_socket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    m_socket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
}

TcpManager::~TcpManager()
{
    stopHeartbeat();
    stopReconnect();
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
        m_socket->waitForDisconnected(1000);
    }
}

bool TcpManager::connect(const QString &host, quint16 port)
{
    m_host = host;
    m_port = port;
    m_manualDisconnect = false;
    m_reconnectCount = 0;

    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
        m_socket->waitForDisconnected(1000);
    }

    m_receiveBuffer.clear();
    m_socket->connectToHost(host, port);

    if (m_socket->waitForConnected(5000)) {
        return true;
    }

    if (m_reconnectEnabled) {
        startReconnect();
    }
    return false;
}

void TcpManager::disconnect()
{
    m_manualDisconnect = true;
    stopHeartbeat();
    stopReconnect();
    m_receiveBuffer.clear();

    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
        m_socket->waitForDisconnected(1000);
    }
}

bool TcpManager::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

qint64 TcpManager::sendData(const QByteArray &data)
{
    if (m_socket->state() != QAbstractSocket::ConnectedState) {
        return -1;
    }

    qint64 written = m_socket->write(data);
    if (written > 0) {
        m_socket->flush();
    }
    return written;
}

void TcpManager::setHeartbeatEnabled(bool enabled)
{
    m_heartbeatEnabled = enabled;
    if (!enabled) {
        stopHeartbeat();
    }
}

void TcpManager::setReconnectEnabled(bool enabled)
{
    m_reconnectEnabled = enabled;
    if (!enabled) {
        stopReconnect();
    }
}

void TcpManager::onReadyRead()
{
    QByteArray newData = m_socket->readAll();
    m_receiveBuffer.append(newData);

    processBuffer();
}

void TcpManager::processBuffer()
{
    int startPos = m_receiveBuffer.indexOf('{');
    int endPos = m_receiveBuffer.indexOf('}');

    while (startPos != -1 && endPos != -1 && endPos > startPos) {
        QByteArray jsonData = m_receiveBuffer.mid(startPos, endPos - startPos + 1);

        QJsonDocument doc = QJsonDocument::fromJson(jsonData);
        if (doc.isObject()) {
            emit dataReceived(jsonData);
        }

        m_receiveBuffer = m_receiveBuffer.mid(endPos + 1);
        startPos = m_receiveBuffer.indexOf('{');
        endPos = m_receiveBuffer.indexOf('}');
    }

    if (m_receiveBuffer.size() > 102400) {
        Logger::instance()->warning(tr("TCP接收缓冲区溢出，清除数据"));
        m_receiveBuffer.clear();
    }
}

void TcpManager::onConnected()
{
    m_reconnectCount = 0;
    stopReconnect();

    if (m_heartbeatEnabled) {
        startHeartbeat();
    }

    Logger::instance()->info(tr("TCP连接成功: %1:%2")
                             .arg(m_socket->peerAddress().toString())
                             .arg(m_socket->peerPort()));
    emit connected();
}

void TcpManager::onDisconnected()
{
    stopHeartbeat();

    Logger::instance()->info(tr("TCP连接已断开"));
    emit disconnected();

    if (!m_manualDisconnect && m_reconnectEnabled) {
        startReconnect();
    }
}

void TcpManager::onErrorOccurred(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    Logger::instance()->error(tr("TCP错误: %1").arg(m_socket->errorString()));
    emit errorOccurred(m_socket->errorString());
}

void TcpManager::onHeartbeatTimeout()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QJsonObject heartbeatObj;
        heartbeatObj["type"] = "heartbeat";
        heartbeatObj["timestamp"] = QDateTime::currentSecsSinceEpoch();
        QJsonDocument doc(heartbeatObj);
        QByteArray heartbeatData = doc.toJson(QJsonDocument::Compact) + "\n";
        m_socket->write(heartbeatData);
        m_socket->flush();
    }
}

void TcpManager::onReconnectTimer()
{
    if (m_manualDisconnect) {
        stopReconnect();
        return;
    }

    m_reconnectCount++;
    Logger::instance()->info(tr("正在尝试重连 (%1/%2)...")
                             .arg(m_reconnectCount).arg(m_maxReconnectCount));
    emit reconnecting();

    m_socket->connectToHost(m_host, m_port);

    if (m_socket->waitForConnected(3000)) {
        return;
    }

    if (m_reconnectCount >= m_maxReconnectCount) {
        stopReconnect();
        Logger::instance()->error(tr("重连失败，已达到最大重试次数"));
        emit reconnectFailed();
    }
}

void TcpManager::startHeartbeat()
{
    if (!m_heartbeatTimer->isActive()) {
        m_heartbeatTimer->start();
    }
}

void TcpManager::stopHeartbeat()
{
    if (m_heartbeatTimer->isActive()) {
        m_heartbeatTimer->stop();
    }
}

void TcpManager::startReconnect()
{
    if (!m_reconnectTimer->isActive()) {
        m_reconnectCount = 0;
        m_reconnectTimer->start();
    }
}

void TcpManager::stopReconnect()
{
    if (m_reconnectTimer->isActive()) {
        m_reconnectTimer->stop();
    }
}
