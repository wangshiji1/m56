#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QDateTimeAxis>
#include <QTimer>
#include "../device/deviceinfo.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ChartWidget; }
QT_END_NAMESPACE

QT_CHARTS_USE_NAMESPACE

class ChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChartWidget(QWidget *parent = nullptr);
    ~ChartWidget();

public slots:
    void onSensorDataReceived(const SensorData &data);

private slots:
    void onShowTempChanged(bool checked);
    void onShowHumidityChanged(bool checked);
    void onShowPm25Changed(bool checked);
    void onShowCo2Changed(bool checked);
    void onClearData();
    void onTimeRangeChanged(int index);
    void onAutoScaleChanged(bool checked);

private:
    void initChart();
    void setupSeries();
    void addDataPoint(const QString &name, qreal value);
    void updateAxisRanges();
    void trimData();

private:
    Ui::ChartWidget *ui;
    QChart *m_chart;
    QDateTimeAxis *m_axisX;
    QValueAxis *m_axisY;
    QMap<QString, QLineSeries*> m_series;
    QMap<QString, QList<QPointF>> m_dataPoints;
    qint64 m_timeRangeMs;
    int m_maxDataPoints;
    bool m_autoScale;
    static const int MAX_POINTS = 1000;
};

#endif
