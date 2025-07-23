#include "rdevice.h"

RDevice::RDevice(QWidget* parent)
{
    this->setParent(parent);
}

RDevice::~RDevice()
{
}

void RDevice::setUpdatePeriod(int period_ms)
{
    this->updatePeriod = period_ms;
}

int RDevice::getUpdatePeriod()
{
    return this->updatePeriod;
}

void RDevice::setParent(QWidget* parent)
{
    this->parent = parent;
}

QWidget* RDevice::getParent()
{
    return this->parent;
}
