#ifndef FIRMWAREUPDATEWIDGET_H
#define FIRMWAREUPDATEWIDGET_H

#include <QWidget>
#include <QProgressBar>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class FirmwareUpdateWidget; }
QT_END_NAMESPACE

class FirmwareUpdateWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FirmwareUpdateWidget(QWidget *parent = nullptr);
    ~FirmwareUpdateWidget();

signals:
    void sendFirmwareData(const QByteArray &data);

private slots:
    void onSelectFile();
    void onStartUpdate();
    void onCancelUpdate();
    void onUpdateTimeout();
    void onFirmwareAck(bool success, int progress);

private:
    void initUI();
    bool verifyFirmwareFile(const QString &filePath);
    void startFirmwareTransfer();
    void sendNextPacket();

private:
    Ui::FirmwareUpdateWidget *ui;
    QString m_firmwarePath;
    QByteArray m_firmwareData;
    int m_currentPacketIndex;
    int m_totalPackets;
    bool m_isUpdating;
    QTimer *m_updateTimer;
    static const int PACKET_SIZE = 1024;
};

#endif
