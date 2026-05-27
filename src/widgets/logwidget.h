#ifndef LOGWIDGET_H
#define LOGWIDGET_H

#include <QWidget>
#include <QTextEdit>
#include <QComboBox>

QT_BEGIN_NAMESPACE
namespace Ui { class LogWidget; }
QT_END_NAMESPACE

class LogWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LogWidget(QWidget *parent = nullptr);
    ~LogWidget();

public slots:
    void appendLog(const QString &level, const QString &message);
    void appendLog(const QString &level, const QString &message, const QString &timestamp);

private slots:
    void onClearLog();
    void onExportLog();
    void onFilterChanged(int index);

private:
    void initUI();
    QString formatLogMessage(const QString &level, const QString &message, const QString &timestamp);
    QString sanitizeMessage(const QString &message);

private:
    Ui::LogWidget *ui;
    QStringList m_allLogs;
    QString m_currentFilter;
};

#endif
