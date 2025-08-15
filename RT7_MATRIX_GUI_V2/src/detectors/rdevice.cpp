#include "rdevice.h"
#include <iostream>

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

RWidget* RDevice::getWidget()
{
    return this->rwidget;
}

void RDevice::setExternalFrameList(FrameList* frameList)
{
    this->frameList = frameList;
}

void RDevice::startCapture()
{
    this->isCaptureEnabled = true;
}

void RDevice::stopCapture()
{
    this->isCaptureEnabled = false;
}

void RDevice::drawFrame(int index)
{
    this->lastDrawnFrameIndex = index;
}

bool RDevice::saveLastFrameDataToFile(const QString& filename)
{
    Q_UNUSED(filename);
    return false;
}

FrameList* RDevice::getExternalFrameList()
{
    return this->frameList;
}

void RDevice::setWidget(RWidget* rwidget)
{
    if(this->rwidget)
    {
        delete this->rwidget;
    }
    this->rwidget = rwidget;
}

bool RDevice::captureEnabled()
{
    return this->isCaptureEnabled;
}

int RDevice::getLastDrawnFrameIndex()
{
    return this->lastDrawnFrameIndex;
}
