#include "detectornames.h"
#include "settings.h"
#include "rmatrixemul.h"
#include "rfake.h"

DetectorNames::DetectorNames()
{
}

QStringList DetectorNames::list()
{
    return DetectorNames::instance().detList;
}

RDevice* DetectorNames::createDevice(const QString & name)
{
    RDevice* device = nullptr;
    if(name == DetectorNames::instance().RMATRIX_Emulator)
    {
        device = new RMATRIXEmul();
    }
    else
    {
        device = new RMATRIXEmul(); // default device
    }
    return device;
}

RDevice* DetectorNames::createSelectedDevice()
{
    QString name = Settings::get(Settings::Key::Type, Settings::Section::Detector).toString();
    return createDevice(name);
}

RDevice* DetectorNames::createFakeDevice()
{
    return new RFAKE();
}

DetectorNames & DetectorNames::instance()
{
    static DetectorNames singleton;
    return singleton;
}
