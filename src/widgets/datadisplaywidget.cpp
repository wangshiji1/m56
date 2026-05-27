#include "datadisplaywidget.h"
#include "ui_datadisplaywidget.h"
#include "../utils/logger.h"
#include <QDateTime>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

DataDisplayWidget::DataDisplayWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DataDisplayWidget)
{
    ui->setupUi(this);
    initUI();
}

DataDisplayWidget::~DataDisplayWidget()
{
    delete ui;
}

void DataDisplayWidget::initUI()
{
    QStringList headers;
    headers << tr("时间") << tr("温度(℃)") << tr("湿度(%RH)")
            << tr("PM1.0(μg/m³)") << tr("PM2.5(μg/m³)") << tr("PM10(μg/m³)")
            << tr("CO2(ppm)") << tr("TVOC(ppb)") << tr("甲醛(μg/m³)");
    ui->historyTable->setColumnCount(headers.size());
    ui->historyTable->setHorizontalHeaderLabels(headers);
    ui->historyTable->horizontalHeader()->setStretchLastSection(true);
    ui->historyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->btnExport, &QPushButton::clicked, this, &DataDisplayWidget::onExportData);
    connect(ui->btnClear, &QPushButton::clicked, this, &DataDisplayWidget::onClearHistory);
}

void DataDisplayWidget::onSensorDataReceived(const SensorData &data)
{
    m_currentData = data;
    updateDisplayValues(data);
    addToHistory(data);

    QString alarm = checkAlarm(data);
    if (!alarm.isEmpty()) {
        ui->lblAlarmStatus->setStyleSheet("color: red; font-weight: bold;");
        ui->lblAlarmStatus->setText(tr("报警: %1").arg(alarm));
    } else {
        ui->lblAlarmStatus->setStyleSheet("color: green;");
        ui->lblAlarmStatus->setText(tr("正常"));
    }
}

void DataDisplayWidget::updateDisplayValues(const SensorData &data)
{
    ui->lblTemperature->setText(QString::number(data.temperature, 'f', 1));
    ui->lblHumidity->setText(QString::number(data.humidity, 'f', 1));
    ui->lblPm1_0->setText(QString::number(data.pm1_0, 'f', 1));
    ui->lblPm2_5->setText(QString::number(data.pm2_5, 'f', 1));
    ui->lblPm10->setText(QString::number(data.pm10, 'f', 1));
    ui->lblCo2->setText(QString::number(data.co2, 'f', 0));
    ui->lblTvoc->setText(QString::number(data.tvoc, 'f', 1));
    ui->lblFormaldehyde->setText(QString::number(data.formaldehyde, 'f', 2));
    ui->lblUpdateTime->setText(data.timestamp);
}

void DataDisplayWidget::addToHistory(const SensorData &data)
{
    m_historyData.append(data);
    if (m_historyData.size() > 1000) {
        m_historyData.removeFirst();
    }

    int row = ui->historyTable->rowCount();
    ui->historyTable->insertRow(row);

    ui->historyTable->setItem(row, 0, new QTableWidgetItem(data.timestamp));
    ui->historyTable->setItem(row, 1, new QTableWidgetItem(QString::number(data.temperature, 'f', 1)));
    ui->historyTable->setItem(row, 2, new QTableWidgetItem(QString::number(data.humidity, 'f', 1)));
    ui->historyTable->setItem(row, 3, new QTableWidgetItem(QString::number(data.pm1_0, 'f', 1)));
    ui->historyTable->setItem(row, 4, new QTableWidgetItem(QString::number(data.pm2_5, 'f', 1)));
    ui->historyTable->setItem(row, 5, new QTableWidgetItem(QString::number(data.pm10, 'f', 1)));
    ui->historyTable->setItem(row, 6, new QTableWidgetItem(QString::number(data.co2, 'f', 0)));
    ui->historyTable->setItem(row, 7, new QTableWidgetItem(QString::number(data.tvoc, 'f', 1)));
    ui->historyTable->setItem(row, 8, new QTableWidgetItem(QString::number(data.formaldehyde, 'f', 2)));

    ui->historyTable->scrollToBottom();
}

QString DataDisplayWidget::checkAlarm(const SensorData &data)
{
    QStringList alarms;

    if (data.temperature > 50 || data.temperature < -10) {
        alarms << tr("温度异常");
    }
    if (data.humidity > 100 || data.humidity < 0) {
        alarms << tr("湿度异常");
    }
    if (data.pm2_5 > 75) {
        alarms << tr("PM2.5超标");
    }
    if (data.co2 > 1500) {
        alarms << tr("CO2超标");
    }

    return alarms.join(", ");
}

void DataDisplayWidget::onExportData()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("导出数据"),
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + "_data.csv",
        tr("CSV文件 (*.csv)"));

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("错误"), tr("无法创建文件"));
        return;
    }

    QTextStream out(&file);

    QStringList headers;
    headers << tr("时间") << tr("温度(℃)") << tr("湿度(%RH)")
            << tr("PM1.0(μg/m³)") << tr("PM2.5(μg/m³)") << tr("PM10(μg/m³)")
            << tr("CO2(ppm)") << tr("TVOC(ppb)") << tr("甲醛(μg/m³)");
    out << headers.join(",") << endl;

    for (const SensorData &data : m_historyData) {
        QStringList row;
        row << data.timestamp
            << QString::number(data.temperature, 'f', 1)
            << QString::number(data.humidity, 'f', 1)
            << QString::number(data.pm1_0, 'f', 1)
            << QString::number(data.pm2_5, 'f', 1)
            << QString::number(data.pm10, 'f', 1)
            << QString::number(data.co2, 'f', 0)
            << QString::number(data.tvoc, 'f', 1)
            << QString::number(data.formaldehyde, 'f', 2);
        out << row.join(",") << endl;
    }

    file.close();
    Logger::instance()->info(tr("数据已导出到: %1").arg(fileName));
    QMessageBox::information(this, tr("成功"), tr("数据导出成功"));
}

void DataDisplayWidget::onClearHistory()
{
    if (QMessageBox::question(this, tr("确认"), tr("确定要清空历史数据吗？"))
        == QMessageBox::Yes) {
        m_historyData.clear();
        ui->historyTable->setRowCount(0);
        Logger::instance()->info(tr("历史数据已清空"));
    }
}
