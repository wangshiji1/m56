#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QMutex>

class Logger : public QObject
{
    Q_OBJECT
public:
    enum LogLevel {
        Debug,
        Info,
        Warning,
        Error
    };

    static Logger* instance();

    void debug(const QString &message);
    void info(const QString &message);
    void warning(const QString &message);
    void error(const QString &message);

    void setLogToFile(bool enable);
    void setLogFilePath(const QString &path);
    QStringList getLogMessages() const;

signals:
    void logAdded(const QString &level, const QString &message, const QString &timestamp);

private:
    explicit Logger(QObject *parent = nullptr);
    ~Logger();

    void log(LogLevel level, const QString &message);
    QString levelToString(LogLevel level) const;
    QString sanitizeMessage(const QString &message);

    static Logger *m_instance;
    QFile *m_logFile;
    QTextStream *m_logStream;
    QMutex m_mutex;
    QStringList m_logMessages;
    bool m_logToFile;
};

#endif
