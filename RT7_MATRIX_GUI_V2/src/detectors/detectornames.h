#ifndef DETECTORNAMES_H
#define DETECTORNAMES_H

#include <QStringList>
#include <QWidget>
#include "rdevice.h"

class DetectorNames
{
public:
    static QStringList list();
    static RDevice* createDevice(const QString & name);
    static RDevice* createSelectedDevice();
    static RDevice* createFakeDevice();

    const QString RMATRIX_Emulator = "RSCAN MQA (эмулятор)";
    const QString RMIC = "RMIC";

private:
    QStringList detList = {
        RMATRIX_Emulator,
        RMIC
        /* add new name here */
    };

    static DetectorNames & instance();
    DetectorNames();
    DetectorNames(const DetectorNames &) = delete;
    DetectorNames & operator = (const DetectorNames &) = delete;
};

#endif // DETECTORNAMES_H
