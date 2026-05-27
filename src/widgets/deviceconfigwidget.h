#ifndef DEVICECONFIGWIDGET_H
#define DEVICECONFIGWIDGET_H

#include <QWidget>
#include "../device/deviceinfo.h"

QT_BEGIN_NAMESPACE
namespace Ui { class DeviceConfigWidget; }
QT_END_NAMESPACE

class DeviceConfigWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DeviceConfigWidget(QWidget *parent = nullptr);
    ~DeviceConfigWidget();

signals:
    void sendCommand(const QString &command);

private slots:
    void onReadConfig();
    void onWriteConfig();
    void onRestoreDefault();

private:
    void initUI();
    DeviceConfig getConfigFromUI() const;
    void setConfigToUI(const DeviceConfig &config);
    bool checkNetworkParamsChanged() const;

private:
    Ui::DeviceConfigWidget *ui;
    DeviceConfig m_currentConfig;
    DeviceConfig m_originalConfig;
};

#endif
