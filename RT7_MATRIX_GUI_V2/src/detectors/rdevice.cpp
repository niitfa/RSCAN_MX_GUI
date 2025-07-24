#include "rdevice.h"

/* RDevice::RDevice(QWidget* parent)
{
    this->setParent(parent);
} */

RDevice::RDevice()
{}

RDevice::~RDevice()
{
    delete rwidget;
}

void RDevice::setUpdatePeriod(int period_ms)
{
    this->updatePeriod = period_ms;
}

int RDevice::getUpdatePeriod()
{
    return this->updatePeriod;
}

/* void RDevice::setParent(QWidget* parent)
{
    this->parent = parent;
}

QWidget* RDevice::getParent()
{
    return this->parent;
} */

RWidget* RDevice::getWidget()
{
    return this->rwidget;
}

void RDevice::setWidget(RWidget* rwidget)
{
    if(this->rwidget)
    {
        delete this->rwidget;
    }
    this->rwidget = rwidget;
}
