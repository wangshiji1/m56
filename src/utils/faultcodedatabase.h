#ifndef FAULTCODEDATABASE_H
#define FAULTCODEDATABASE_H

#include <QObject>
#include <QMap>
#include <QStringList>

struct FaultCodeInfo
{
    QString code;
    QString name;
    QString description;
    QString cause;
    QString solution;
    QString severity;
    QStringList affectedDevices;
};

class FaultCodeDatabase : public QObject
{
    Q_OBJECT

public:
    static FaultCodeDatabase* instance();

    QList<FaultCodeInfo> getAllFaultCodes() const;
    FaultCodeInfo getFaultCode(const QString &code) const;
    QList<FaultCodeInfo> searchFaultCodes(const QString &keyword) const;
    QList<FaultCodeInfo> getFaultCodesBySeverity(const QString &severity) const;
    QList<FaultCodeInfo> getFaultCodesByDevice(const QString &deviceModel) const;

private:
    explicit FaultCodeDatabase(QObject *parent = nullptr);
    void initDatabase();

private:
    static FaultCodeDatabase *m_instance;
    QMap<QString, FaultCodeInfo> m_faultCodeMap;
};

#endif
