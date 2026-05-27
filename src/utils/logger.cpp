#include "logger.h"
#include <QDateTime>
#include <QCoreApplication>
#include <QDir>
#include <QTextStream>

Logger* Logger::m_instance = nullptr;

Logger::Logger(QObject *parent)
    : QObject(parent)
    , m_logFile(nullptr)
    , m_logStream(nullptr)
    , m_logToFile(false)
{
}

Logger::~Logger()
{
    if (m_logStream) {
        delete m_logStream;
    }
    if (m_logFile) {
        if (m_logFile->isOpen()) {
            m_logFile->close();
        }
        delete m_logFile;
    }
}

Logger* Logger::instance()
{
    if (!m_instance) {
        m_instance = new Logger();
    }
    return m_instance;
}

void Logger::debug(const QString &message)
{
    log(Debug, message);
}

void Logger::info(const QString &message)
{
    log(Info, message);
}

void Logger::warning(const QString &message)
{
    log(Warning, message);
}

void Logger::error(const QString &message)
{
    log(Error, message);
}

void Logger::log(LogLevel level, const QString &message)
{
    QMutexLocker locker(&m_mutex);

    QString cleanMessage = sanitizeMessage(message);
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QString levelStr = levelToString(level);
    QString logMessage = QString("[%1] [%2] %3").arg(timestamp).arg(levelStr).arg(cleanMessage);

    m_logMessages.append(logMessage);

    if (m_logMessages.size() > 10000) {
        m_logMessages.removeFirst();
    }

    if (m_logToFile && m_logStream) {
        (*m_logStream) << logMessage << endl;
        m_logStream->flush();
    }

    emit logAdded(levelStr, cleanMessage, timestamp);
}

QString Logger::sanitizeMessage(const QString &message)
{
    QString result = message;

    for (int i = 0; i < 32; ++i) {
        if (i != 9 && i != 10 && i != 13) {
            result.replace(QChar(i), QChar(0xFFFD));
        }
    }

    result.replace(QChar(0xFFFF), QChar(0xFFFD));
    result.replace(QChar(0xFFFE), QChar(0xFFFD));

    return result;
}

QString Logger::levelToString(LogLevel level) const
{
    switch (level) {
    case Debug: return "DEBUG";
    case Info: return "INFO";
    case Warning: return "WARNING";
    case Error: return "ERROR";
    default: return "UNKNOWN";
    }
}

void Logger::setLogToFile(bool enable)
{
    QMutexLocker locker(&m_mutex);
    m_logToFile = enable;

    if (enable && !m_logFile) {
        QString logDir = QCoreApplication::applicationDirPath() + "/logs";
        QDir().mkpath(logDir);
        QString logPath = logDir + "/app_" + QDateTime::currentDateTime().toString("yyyyMMdd") + ".log";

        m_logFile = new QFile(logPath);
        if (m_logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            m_logStream = new QTextStream(m_logFile);
            m_logStream->setCodec("UTF-8");

            if (m_logFile->size() == 0) {
                QByteArray utf8Bom("\xEF\xBB\xBF", 3);
                m_logFile->write(utf8Bom);
            }
        }
    }
}

void Logger::setLogFilePath(const QString &path)
{
    Q_UNUSED(path)
}

QStringList Logger::getLogMessages() const
{
    return m_logMessages;
}
