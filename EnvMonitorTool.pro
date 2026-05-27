QT       += core gui serialport network printsupport charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = EnvMonitorTool
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/communication/serialportmanager.cpp \
    src/communication/tcpmanager.cpp \
    src/communication/communicationbase.cpp \
    src/device/devicemanager.cpp \
    src/device/deviceinfo.cpp \
    src/dataparser/dataparser.cpp \
    src/widgets/datadisplaywidget.cpp \
    src/widgets/deviceconfigwidget.cpp \
    src/widgets/firmwareupdatewidget.cpp \
    src/widgets/logwidget.cpp \
    src/widgets/chartwidget.cpp \
    src/widgets/batchconfigwidget.cpp \
    src/widgets/faultcodelookupwidget.cpp \
    src/utils/logger.cpp \
    src/utils/helper.cpp \
    src/utils/faultcodedatabase.cpp

HEADERS += \
    src/mainwindow.h \
    src/communication/serialportmanager.h \
    src/communication/tcpmanager.h \
    src/communication/communicationbase.h \
    src/device/devicemanager.h \
    src/device/deviceinfo.h \
    src/dataparser/dataparser.h \
    src/widgets/datadisplaywidget.h \
    src/widgets/deviceconfigwidget.h \
    src/widgets/firmwareupdatewidget.h \
    src/widgets/logwidget.h \
    src/widgets/chartwidget.h \
    src/widgets/batchconfigwidget.h \
    src/widgets/faultcodelookupwidget.h \
    src/utils/logger.h \
    src/utils/helper.h \
    src/utils/faultcodedatabase.h

FORMS += \
    ui/mainwindow.ui \
    ui/datadisplaywidget.ui \
    ui/deviceconfigwidget.ui \
    ui/firmwareupdatewidget.ui \
    ui/logwidget.ui \
    ui/chartwidget.ui \
    ui/batchconfigwidget.ui \
    ui/faultcodelookupwidget.ui

RESOURCES += \
    resources/resources.qrc

INCLUDEPATH += src

unix {
    target.path = /usr/bin
    INSTALLS += target
}

win32 {
    RC_ICONS = resources/icons/app.ico
}
