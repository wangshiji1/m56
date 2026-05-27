#ifndef HELPER_H
#define HELPER_H

#include <QObject>
#include <QString>
#include <QByteArray>

class Helper : public QObject
{
    Q_OBJECT
public:
    explicit Helper(QObject *parent = nullptr);

    static QString bytesToHexString(const QByteArray &data);
    static QByteArray hexStringToBytes(const QString &hex);
    static QString formatDataSize(qint64 size);
    static bool validateIpAddress(const QString &ip);
    static bool validatePort(int port);
    static QString generateChecksum(const QByteArray &data);
};

#endif
