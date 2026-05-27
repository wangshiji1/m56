#include "chartwidget.h"
#include "ui_chartwidget.h"
#include "../utils/logger.h"
#include <QVBoxLayout>
#include <QDateTime>
#include <QPen>
#include <QColor>
#include <limits>

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ChartWidget)
    , m_chart(new QChart())
    , m_axisX(new QDateTimeAxis())
    , m_axisY(new QValueAxis())
    , m_timeRangeMs(5 * 60 * 1000)
    , m_maxDataPoints(MAX_POINTS)
    , m_autoScale(true)
{
    ui->setupUi(this);
    initChart();
    setupSeries();
}

ChartWidget::~ChartWidget()
{
    delete m_chart;
    delete ui;
}

void ChartWidget::initChart()
{
    ui->chartView->setChart(m_chart);
    ui->chartView->setRenderHint(QPainter::Antialiasing);
    ui->chartView->setRubberBand(QChartView::RectangleRubberBand);

    m_chart->setTitle(tr("实时监测数据曲线"));
    m_chart->setAnimationOptions(QChart::NoAnimation);

    m_axisX->setFormat("HH:mm:ss");
    m_axisX->setTitleText(tr("时间"));
    m_axisX->setTickCount(10);

    m_axisY->setTitleText(tr("数值"));
    m_axisY->setRange(0, 100);

    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_chart->addAxis(m_axisY, Qt::AlignLeft);

    ui->cmbTimeRange->addItem(tr("1分钟"), 1 * 60 * 1000);
    ui->cmbTimeRange->addItem(tr("5分钟"), 5 * 60 * 1000);
    ui->cmbTimeRange->addItem(tr("15分钟"), 15 * 60 * 1000);
    ui->cmbTimeRange->addItem(tr("30分钟"), 30 * 60 * 1000);
    ui->cmbTimeRange->addItem(tr("1小时"), 60 * 60 * 1000);
    ui->cmbTimeRange->setCurrentIndex(1);

    connect(ui->chkShowTemp, &QCheckBox::toggled, this, &ChartWidget::onShowTempChanged);
    connect(ui->chkShowHumidity, &QCheckBox::toggled, this, &ChartWidget::onShowHumidityChanged);
    connect(ui->chkShowPm25, &QCheckBox::toggled, this, &ChartWidget::onShowPm25Changed);
    connect(ui->chkShowCo2, &QCheckBox::toggled, this, &ChartWidget::onShowCo2Changed);
    connect(ui->btnClear, &QPushButton::clicked, this, &ChartWidget::onClearData);
    connect(ui->cmbTimeRange, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ChartWidget::onTimeRangeChanged);
    connect(ui->chkAutoScale, &QCheckBox::toggled, this, &ChartWidget::onAutoScaleChanged);

    ui->chkAutoScale->setChecked(true);
}

void ChartWidget::setupSeries()
{
    QList<QPair<QString, QColor>> seriesConfig = {
        {"temperature", QColor(255, 100, 100)},
        {"humidity", QColor(100, 100, 255)},
        {"pm2_5", QColor(255, 165, 0)},
        {"co2", QColor(100, 200, 100)}
    };

    for (const auto &config : seriesConfig) {
        QLineSeries *series = new QLineSeries();
        series->setName(config.first);
        series->setPen(QPen(config.second, 2));
        series->setUseOpenGL(true);

        m_chart->addSeries(series);
        series->attachAxis(m_axisX);
        series->attachAxis(m_axisY);

        m_series[config.first] = series;
        m_dataPoints[config.first] = QList<QPointF>();
    }

    m_series["temperature"]->setName(tr("温度(℃)"));
    m_series["humidity"]->setName(tr("湿度(%RH)"));
    m_series["pm2_5"]->setName(tr("PM2.5(μg/m³)"));
    m_series["co2"]->setName(tr("CO₂(ppm)"));

    ui->chkShowTemp->setChecked(true);
    ui->chkShowHumidity->setChecked(true);
    ui->chkShowPm25->setChecked(true);
    ui->chkShowCo2->setChecked(false);
}

void ChartWidget::onSensorDataReceived(const SensorData &data)
{
    qint64 timestamp = QDateTime::currentMSecsSinceEpoch();

    if (ui->chkShowTemp->isChecked()) {
        addDataPoint("temperature", data.temperature);
    }
    if (ui->chkShowHumidity->isChecked()) {
        addDataPoint("humidity", data.humidity);
    }
    if (ui->chkShowPm25->isChecked()) {
        addDataPoint("pm2_5", data.pm2_5);
    }
    if (ui->chkShowCo2->isChecked()) {
        addDataPoint("co2", data.co2);
    }

    updateAxisRanges();
}

void ChartWidget::addDataPoint(const QString &name, qreal value)
{
    if (!m_series.contains(name)) return;

    qint64 timestamp = QDateTime::currentMSecsSinceEpoch();
    QPointF point(timestamp, value);

    QList<QPointF> &points = m_dataPoints[name];
    points.append(point);

    while (points.size() > m_maxDataPoints) {
        points.removeFirst();
    }

    trimData();

    QVector<QPointF> vectorPoints = QVector<QPointF>::fromList(points);
    m_series[name]->replace(vectorPoints);
}

void ChartWidget::trimData()
{
    qint64 now = QDateTime::currentMSecsSinceEpoch();

    for (auto it = m_dataPoints.begin(); it != m_dataPoints.end(); ++it) {
        QList<QPointF> &points = it.value();
        while (!points.isEmpty() && (now - points.first().x()) > m_timeRangeMs) {
            points.removeFirst();
        }
    }
}

void ChartWidget::updateAxisRanges()
{
    qint64 now = QDateTime::currentMSecsSinceEpoch();
    m_axisX->setRange(QDateTime::fromMSecsSinceEpoch(now - m_timeRangeMs),
                      QDateTime::fromMSecsSinceEpoch(now));

    if (m_autoScale) {
        qreal minY = std::numeric_limits<qreal>::max();
        qreal maxY = std::numeric_limits<qreal>::min();

        for (auto it = m_dataPoints.begin(); it != m_dataPoints.end(); ++it) {
            const QList<QPointF> &points = it.value();
            for (const QPointF &point : points) {
                if (point.y() < minY) minY = point.y();
                if (point.y() > maxY) maxY = point.y();
            }
        }

        if (minY != std::numeric_limits<qreal>::max() && maxY != std::numeric_limits<qreal>::min()) {
            qreal range = maxY - minY;
            qreal padding = range * 0.1;
            if (padding < 1) padding = 1;
            m_axisY->setRange(minY - padding, maxY + padding);
        }
    }
}

void ChartWidget::onShowTempChanged(bool checked)
{
    if (m_series.contains("temperature")) {
        m_series["temperature"]->setVisible(checked);
    }
}

void ChartWidget::onShowHumidityChanged(bool checked)
{
    if (m_series.contains("humidity")) {
        m_series["humidity"]->setVisible(checked);
    }
}

void ChartWidget::onShowPm25Changed(bool checked)
{
    if (m_series.contains("pm2_5")) {
        m_series["pm2_5"]->setVisible(checked);
    }
}

void ChartWidget::onShowCo2Changed(bool checked)
{
    if (m_series.contains("co2")) {
        m_series["co2"]->setVisible(checked);
    }
}

void ChartWidget::onClearData()
{
    for (auto it = m_dataPoints.begin(); it != m_dataPoints.end(); ++it) {
        it.value().clear();
        m_series[it.key()]->clear();
    }
    Logger::instance()->info(tr("曲线数据已清空"));
}

void ChartWidget::onTimeRangeChanged(int index)
{
    m_timeRangeMs = ui->cmbTimeRange->itemData(index).toLongLong();
    updateAxisRanges();
}

void ChartWidget::onAutoScaleChanged(bool checked)
{
    m_autoScale = checked;
    if (!checked) {
        m_axisY->setRange(0, 100);
    }
}
