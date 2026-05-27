#ifndef FAULTCODELOOKUPWIDGET_H
#define FAULTCODELOOKUPWIDGET_H

#include <QWidget>
#include "../utils/faultcodedatabase.h"

QT_BEGIN_NAMESPACE
namespace Ui { class FaultCodeLookupWidget; }
QT_END_NAMESPACE

class FaultCodeLookupWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FaultCodeLookupWidget(QWidget *parent = nullptr);
    ~FaultCodeLookupWidget();

private slots:
    void onSearchClicked();
    void onCodeSelected(int row, int column);
    void onFilterSeverityChanged(int index);
    void onFilterDeviceChanged(int index);
    void onQuickLookupClicked();

private:
    void initUI();
    void loadFaultCodes(const QList<FaultCodeInfo> &codes);
    void displayFaultCode(const FaultCodeInfo &info);
    QString getSeverityColor(const QString &severity) const;

private:
    Ui::FaultCodeLookupWidget *ui;
};

#endif
