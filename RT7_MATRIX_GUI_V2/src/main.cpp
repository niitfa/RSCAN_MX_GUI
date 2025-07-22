#include "mainwindow.h"
#include <QApplication>

/* Settings includes */
#include <QtCore/QCoreApplication>
#include <QUrl>
#include <QFile>
#include <QString>
#include "settings.h"

#include <iostream>

void setup();

int main(int argc, char *argv[])
{
    setup();
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}

void setup()
{
    QCoreApplication::setOrganizationName("RT7");
    QCoreApplication::setApplicationName("Detector debug utility");
    QFile cfgDefaults(":/config/default.cfg");
    cfgDefaults.open(QIODevice::ReadOnly);
    Settings::setDefaults(cfgDefaults.readAll());
}

