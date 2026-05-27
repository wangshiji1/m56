#ifndef DATADISPLAYWIDGET_H
#define DATADISPLAYWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include <QTimer>
#include "../device/deviceinfo.h"

QT_BEGIN_NAMESPACE
namespace Ui { class DataDisplayWidget; }
QT_END_NAMESPACE

class DataDisplayWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DataDisplayWidget(QWidget *parent = nullptr);
    ~DataDisplayWidget();

public slots:
    void onSensorDataReceived(const SensorData &data);

private slots:
    void onExportData();
    void onClearHistory();

private:
    void initUI();
    void updateDisplayValues(const SensorData &data);
    void addToHistory(const SensorData &data);
    QString checkAlarm(const SensorData &data);

private:
    Ui::DataDisplayWidget *ui;
    QList<SensorData> m_historyData;
    SensorData m_currentData;
};

#endif
