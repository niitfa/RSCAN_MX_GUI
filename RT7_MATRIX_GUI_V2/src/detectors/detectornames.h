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

    const QString RSCAN_MX_Emulator = "RSCAN MX (эмулятор)";
    const QString RSCAN_MX_Dev_V2 = "RSCAN MX Dev V2";
    const QString RSCAN_MX_Dev_V3 = "RSCAN MX Dev V3";
    const QString RMIC = "RMIC";

private:
    QStringList detList = {
        RSCAN_MX_Emulator,
        RSCAN_MX_Dev_V2,
        RSCAN_MX_Dev_V3,
        RMIC
        /* add new name here */
    };

    static DetectorNames & instance();
    DetectorNames();
    DetectorNames(const DetectorNames &) = delete;
    DetectorNames & operator = (const DetectorNames &) = delete;
};

#endif // DETECTORNAMES_H
