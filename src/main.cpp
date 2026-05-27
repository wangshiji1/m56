#include <QApplication>
#include <QTextCodec>
#include <QFile>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName("EnvMonitor");
    QCoreApplication::setApplicationName("EnvMonitorTool");
    QCoreApplication::setApplicationVersion("1.0.0");

    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

    QFile styleFile(":/styles/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString style = styleFile.readAll();
        a.setStyleSheet(style);
        styleFile.close();
    }

    MainWindow w;
    w.show();

    return a.exec();
}
