#include "detectornames.h"
#include "settings.h"
#include "rmatrixemul.h"
#include "rfake.h"
#include "rscanmxdev2.h"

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
    if(name == DetectorNames::instance().RSCAN_MX_Emulator)
    {
        device = new RMATRIXEmul();
    }
    else if (name == DetectorNames::instance().RSCAN_MX_Dev_V2)
    {
        RSCANMXDev2* mxDevV2 = new RSCANMXDev2();
        /* Read settings */
        std::string ip = Settings::get(Settings::Key::IP, Settings::Section::Detector).toString().toStdString();
        uint16_t port = static_cast<uint16_t>(Settings::get(Settings::Key::OutputPort, Settings::Section::Detector).toInt());
        /* Set settings */
        mxDevV2->setIP(ip);
        mxDevV2->setPort(port);
        device = mxDevV2;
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
