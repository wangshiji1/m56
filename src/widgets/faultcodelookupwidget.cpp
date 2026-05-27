#include "faultcodelookupwidget.h"
#include "ui_faultcodelookupwidget.h"
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QColor>

FaultCodeLookupWidget::FaultCodeLookupWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FaultCodeLookupWidget)
{
    ui->setupUi(this);
    initUI();
}

FaultCodeLookupWidget::~FaultCodeLookupWidget()
{
    delete ui;
}

void FaultCodeLookupWidget::initUI()
{
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels({tr("故障码"), tr("名称"), tr("严重程度"), tr("适用设备")});
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setAlternatingRowColors(true);

    ui->cmbSeverity->addItem(tr("全部"), "ALL");
    ui->cmbSeverity->addItem(tr("致命 FATAL"), "FATAL");
    ui->cmbSeverity->addItem(tr("错误 ERROR"), "ERROR");
    ui->cmbSeverity->addItem(tr("警告 WARNING"), "WARNING");
    ui->cmbSeverity->addItem(tr("报警 ALARM"), "ALARM");
    ui->cmbSeverity->addItem(tr("信息 INFO"), "INFO");

    ui->cmbDevice->addItem(tr("全部设备"), "ALL");
    ui->cmbDevice->addItem("A1", "A1");
    ui->cmbDevice->addItem("A2", "A2");
    ui->cmbDevice->addItem("B1", "B1");

    connect(ui->btnSearch, &QPushButton::clicked, this, &FaultCodeLookupWidget::onSearchClicked);
    connect(ui->btnQuickLookup, &QPushButton::clicked, this, &FaultCodeLookupWidget::onQuickLookupClicked);
    connect(ui->cmbSeverity, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FaultCodeLookupWidget::onFilterSeverityChanged);
    connect(ui->cmbDevice, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FaultCodeLookupWidget::onFilterDeviceChanged);
    connect(ui->tableWidget, &QTableWidget::cellClicked,
            this, &FaultCodeLookupWidget::onCodeSelected);

    loadFaultCodes(FaultCodeDatabase::instance()->getAllFaultCodes());
}

void FaultCodeLookupWidget::loadFaultCodes(const QList<FaultCodeInfo> &codes)
{
    ui->tableWidget->setRowCount(codes.size());

    for (int i = 0; i < codes.size(); ++i) {
        const FaultCodeInfo &info = codes[i];

        QTableWidgetItem *codeItem = new QTableWidgetItem(info.code);
        codeItem->setForeground(QBrush(QColor(getSeverityColor(info.severity))));

        QTableWidgetItem *nameItem = new QTableWidgetItem(info.name);
        QTableWidgetItem *severityItem = new QTableWidgetItem(info.severity);
        severityItem->setForeground(QBrush(QColor(getSeverityColor(info.severity))));

        QTableWidgetItem *deviceItem = new QTableWidgetItem(info.affectedDevices.join(", "));

        ui->tableWidget->setItem(i, 0, codeItem);
        ui->tableWidget->setItem(i, 1, nameItem);
        ui->tableWidget->setItem(i, 2, severityItem);
        ui->tableWidget->setItem(i, 3, deviceItem);
    }

    ui->tableWidget->resizeColumnsToContents();
    ui->lblResultCount->setText(tr("共 %1 条记录").arg(codes.size()));
}

void FaultCodeLookupWidget::displayFaultCode(const FaultCodeInfo &info)
{
    if (info.code.isEmpty()) {
        ui->lblCodeValue->clear();
        ui->lblNameValue->clear();
        ui->lblSeverityValue->clear();
        ui->lblDevicesValue->clear();
        ui->txtDescription->clear();
        ui->txtCause->clear();
        ui->txtSolution->clear();
        return;
    }

    ui->lblCodeValue->setText(info.code);
    ui->lblCodeValue->setStyleSheet(QString("color: %1; font-weight: bold;").arg(getSeverityColor(info.severity)));

    ui->lblNameValue->setText(info.name);
    ui->lblSeverityValue->setText(info.severity);
    ui->lblSeverityValue->setStyleSheet(QString("color: %1; font-weight: bold;").arg(getSeverityColor(info.severity)));

    ui->lblDevicesValue->setText(info.affectedDevices.join(", "));
    ui->txtDescription->setText(info.description);
    ui->txtCause->setText(info.cause);
    ui->txtSolution->setText(info.solution);
}

QString FaultCodeLookupWidget::getSeverityColor(const QString &severity) const
{
    QString upper = severity.toUpper();
    if (upper == "FATAL") return "#8B0000";
    if (upper == "ERROR") return "#FF0000";
    if (upper == "WARNING") return "#FFA500";
    if (upper == "ALARM") return "#FF6600";
    if (upper == "INFO") return "#0066CC";
    return "#000000";
}

void FaultCodeLookupWidget::onSearchClicked()
{
    QString keyword = ui->leSearch->text().trimmed();
    if (keyword.isEmpty()) {
        loadFaultCodes(FaultCodeDatabase::instance()->getAllFaultCodes());
    } else {
        loadFaultCodes(FaultCodeDatabase::instance()->searchFaultCodes(keyword));
    }
}

void FaultCodeLookupWidget::onQuickLookupClicked()
{
    QString code = ui->leQuickCode->text().trimmed().toUpper();
    if (code.isEmpty()) {
        return;
    }

    FaultCodeInfo info = FaultCodeDatabase::instance()->getFaultCode(code);
    displayFaultCode(info);

    if (info.code.isEmpty()) {
        ui->txtDescription->setText(tr("未找到故障码: %1").arg(code));
    }
}

void FaultCodeLookupWidget::onCodeSelected(int row, int column)
{
    Q_UNUSED(column)
    QString code = ui->tableWidget->item(row, 0)->text();
    FaultCodeInfo info = FaultCodeDatabase::instance()->getFaultCode(code);
    displayFaultCode(info);
}

void FaultCodeLookupWidget::onFilterSeverityChanged(int index)
{
    QString severity = ui->cmbSeverity->itemData(index).toString();
    QString device = ui->cmbDevice->currentData().toString();

    QList<FaultCodeInfo> codes = FaultCodeDatabase::instance()->getAllFaultCodes();

    if (severity != "ALL") {
        QList<FaultCodeInfo> filtered;
        for (const FaultCodeInfo &info : codes) {
            if (info.severity.toUpper() == severity.toUpper()) {
                filtered.append(info);
            }
        }
        codes = filtered;
    }

    if (device != "ALL") {
        QList<FaultCodeInfo> filtered;
        for (const FaultCodeInfo &info : codes) {
            if (info.affectedDevices.contains(device, Qt::CaseInsensitive)) {
                filtered.append(info);
            }
        }
        codes = filtered;
    }

    loadFaultCodes(codes);
}

void FaultCodeLookupWidget::onFilterDeviceChanged(int index)
{
    onFilterSeverityChanged(ui->cmbSeverity->currentIndex());
}
