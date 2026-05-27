#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QLabel>
#include "device/devicemanager.h"
#include "widgets/datadisplaywidget.h"
#include "widgets/deviceconfigwidget.h"
#include "widgets/firmwareupdatewidget.h"
#include "widgets/logwidget.h"
#include "widgets/chartwidget.h"
#include "widgets/batchconfigwidget.h"
#include "widgets/faultcodelookupwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onConnectionStateChanged(bool connected);
    void onDeviceInfoReceived(const DeviceInfo &info);
    void onRefreshPorts();

private:
    void initUI();
    void initConnections();
    void updateConnectionUI(bool connected);

private:
    Ui::MainWindow *ui;
    DeviceManager *m_deviceManager;
    DataDisplayWidget *m_dataDisplayWidget;
    DeviceConfigWidget *m_deviceConfigWidget;
    FirmwareUpdateWidget *m_firmwareUpdateWidget;
    LogWidget *m_logWidget;
    ChartWidget *m_chartWidget;
    BatchConfigWidget *m_batchConfigWidget;
    FaultCodeLookupWidget *m_faultCodeLookupWidget;
    QLabel *m_connectionStatusLabel;
};

#endif
