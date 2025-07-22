#include "detectornames.h"

DetectorNames::DetectorNames()
{

}

QStringList DetectorNames::list()
{
    return DetectorNames::instance().detList;
}

DetectorNames & DetectorNames::instance()
{
    static DetectorNames singleton;
    return singleton;
}
