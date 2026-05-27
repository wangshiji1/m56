#include "helper.h"
#include <QHostAddress>
#include <QCryptographicHash>

Helper::Helper(QObject *parent)
    : QObject(parent)
{
}

QString Helper::bytesToHexString(const QByteArray &data)
{
    return data.toHex().toUpper();
}

QByteArray Helper::hexStringToBytes(const QString &hex)
{
    return QByteArray::fromHex(hex.toLatin1());
}

QString Helper::formatDataSize(qint64 size)
{
    if (size < 1024) {
        return QString("%1 B").arg(size);
    } else if (size < 1024 * 1024) {
        return QString("%1 KB").arg(size / 1024.0, 0, 'f', 2);
    } else if (size < 1024 * 1024 * 1024) {
        return QString("%1 MB").arg(size / (1024.0 * 1024.0), 0, 'f', 2);
    } else {
        return QString("%1 GB").arg(size / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    }
}

bool Helper::validateIpAddress(const QString &ip)
{
    QHostAddress address(ip);
    return !address.isNull();
}

bool Helper::validatePort(int port)
{
    return port > 0 && port <= 65535;
}

QString Helper::generateChecksum(const QByteArray &data)
{
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(data);
    return hash.result().toHex();
}
