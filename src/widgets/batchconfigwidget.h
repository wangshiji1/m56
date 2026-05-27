#ifndef BATCHCONFIGWIDGET_H
#define BATCHCONFIGWIDGET_H

#include <QWidget>
#include <QListWidget>
#include "../device/deviceinfo.h"

QT_BEGIN_NAMESPACE
namespace Ui { class BatchConfigWidget; }
QT_END_NAMESPACE

class BatchConfigWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BatchConfigWidget(QWidget *parent = nullptr);
    ~BatchConfigWidget();

    void setDeviceList(const QList<DeviceInfo> &devices);

signals:
    void batchConfigApplied(const QStringList &deviceIds, const DeviceConfig &config);

private slots:
    void onSelectAllClicked();
    void onDeselectAllClicked();
    void onApplyConfigClicked();
    void onLoadTemplateClicked();
    void onSaveTemplateClicked();
    void onDeviceSelectionChanged();

private:
    void initUI();
    void loadConfigToUI(const DeviceConfig &config);
    DeviceConfig getConfigFromUI() const;
    QStringList getSelectedDeviceIds() const;

private:
    Ui::BatchConfigWidget *ui;
    QList<DeviceInfo> m_deviceList;
    DeviceConfig m_templateConfig;
};

#endif
