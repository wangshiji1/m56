#include "logwidget.h"
#include "ui_logwidget.h"
#include "../utils/logger.h"
#include <QDateTime>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QRegularExpression>

LogWidget::LogWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LogWidget)
    , m_currentFilter("ALL")
{
    ui->setupUi(this);
    initUI();

    connect(Logger::instance(), &Logger::logAdded, this, &LogWidget::appendLog);
}

LogWidget::~LogWidget()
{
    delete ui;
}

void LogWidget::initUI()
{
    ui->cmbFilter->addItem(tr("全部"), "ALL");
    ui->cmbFilter->addItem(tr("信息"), "INFO");
    ui->cmbFilter->addItem(tr("警告"), "WARNING");
    ui->cmbFilter->addItem(tr("错误"), "ERROR");
    ui->cmbFilter->addItem(tr("调试"), "DEBUG");

    ui->textLog->setReadOnly(true);
    ui->textLog->setFont(QFont("Consolas", 9));

    connect(ui->btnClear, &QPushButton::clicked, this, &LogWidget::onClearLog);
    connect(ui->btnExport, &QPushButton::clicked, this, &LogWidget::onExportLog);
    connect(ui->cmbFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &LogWidget::onFilterChanged);
}

void LogWidget::appendLog(const QString &level, const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    appendLog(level, message, timestamp);
}

void LogWidget::appendLog(const QString &level, const QString &message, const QString &timestamp)
{
    QString cleanMessage = sanitizeMessage(message);
    QString formattedLog = formatLogMessage(level, cleanMessage, timestamp);
    m_allLogs.append(formattedLog);

    if (m_currentFilter == "ALL" || level == m_currentFilter) {
        QString color;
        if (level == "ERROR") {
            color = "red";
        } else if (level == "WARNING") {
            color = "orange";
        } else if (level == "DEBUG") {
            color = "gray";
        } else {
            color = "black";
        }

        QString escapedLog = formattedLog.toHtmlEscaped();
        ui->textLog->append(QString("<span style='color:%1'>%2</span>").arg(color, escapedLog));
    }
}

QString LogWidget::formatLogMessage(const QString &level, const QString &message, const QString &timestamp)
{
    return QString("[%1] [%2] %3").arg(timestamp).arg(level).arg(message);
}

void LogWidget::onClearLog()
{
    if (QMessageBox::question(this, tr("确认"), tr("确定要清空所有日志吗？"))
        == QMessageBox::Yes) {
        m_allLogs.clear();
        ui->textLog->clear();
    }
}

void LogWidget::onExportLog()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("导出日志"),
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + "_log.txt",
        tr("文本文件 (*.txt)"));

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("错误"), tr("无法创建日志文件"));
        return;
    }

    QByteArray utf8Bom("\xEF\xBB\xBF", 3);
    file.write(utf8Bom);

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out.setGenerateByteOrderMark(false);

    for (const QString &log : m_allLogs) {
        out << log << endl;
    }
    out.flush();

    file.close();
    QMessageBox::information(this, tr("成功"), tr("日志导出成功"));
}

QString LogWidget::sanitizeMessage(const QString &message)
{
    QString result = message;

    result.replace(QChar(0), QChar(0xFFFD));
    result.replace(QChar(1), QChar(0xFFFD));
    result.replace(QChar(2), QChar(0xFFFD));
    result.replace(QChar(3), QChar(0xFFFD));
    result.replace(QChar(4), QChar(0xFFFD));
    result.replace(QChar(5), QChar(0xFFFD));
    result.replace(QChar(6), QChar(0xFFFD));
    result.replace(QChar(7), QChar(0xFFFD));
    result.replace(QChar(8), QChar(0xFFFD));
    result.replace(QChar(11), QChar(0xFFFD));
    result.replace(QChar(12), QChar(0xFFFD));
    result.replace(QChar(14), QChar(0xFFFD));
    result.replace(QChar(15), QChar(0xFFFD));
    result.replace(QChar(16), QChar(0xFFFD));
    result.replace(QChar(17), QChar(0xFFFD));
    result.replace(QChar(18), QChar(0xFFFD));
    result.replace(QChar(19), QChar(0xFFFD));
    result.replace(QChar(20), QChar(0xFFFD));
    result.replace(QChar(21), QChar(0xFFFD));
    result.replace(QChar(22), QChar(0xFFFD));
    result.replace(QChar(23), QChar(0xFFFD));
    result.replace(QChar(24), QChar(0xFFFD));
    result.replace(QChar(25), QChar(0xFFFD));
    result.replace(QChar(26), QChar(0xFFFD));
    result.replace(QChar(27), QChar(0xFFFD));
    result.replace(QChar(28), QChar(0xFFFD));
    result.replace(QChar(29), QChar(0xFFFD));
    result.replace(QChar(30), QChar(0xFFFD));
    result.replace(QChar(31), QChar(0xFFFD));

    result.replace(QChar(0xFFFF), QChar(0xFFFD));
    result.replace(QChar(0xFFFE), QChar(0xFFFD));

    return result;
}

void LogWidget::onFilterChanged(int index)
{
    m_currentFilter = ui->cmbFilter->itemData(index).toString();
    ui->textLog->clear();

    for (const QString &log : m_allLogs) {
        if (m_currentFilter == "ALL" || log.contains("[" + m_currentFilter + "]")) {
            QString color = "black";
            if (log.contains("[ERROR]")) {
                color = "red";
            } else if (log.contains("[WARNING]")) {
                color = "orange";
            } else if (log.contains("[DEBUG]")) {
                color = "gray";
            }
            QString escapedLog = log.toHtmlEscaped();
            ui->textLog->append(QString("<span style='color:%1'>%2</span>").arg(color, escapedLog));
        }
    }
}
