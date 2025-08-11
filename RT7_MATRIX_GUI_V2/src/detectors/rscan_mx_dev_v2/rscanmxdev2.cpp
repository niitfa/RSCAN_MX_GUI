#include "rscanmxdev2.h"
#include <QThread>
#include <QObject>
#include <iostream>
#include <QtMath>

RSCANMXDev2::RSCANMXDev2() : RDevice()
{
    this->displayWidget();
    this->setUpdatePeriod(10);
    this->initData();
}

RSCANMXDev2::~RSCANMXDev2()
{
    delete receiver;
}

void RSCANMXDev2::update()
{
    if(this->receiver)
    {
        uint32_t currentID = this->receiver->getMessageID();
        if(currentID > this->msgID)
        {
            this->msgID = currentID;
            this->updateData();
            if(this->RDevice::getWidget() && this->streamEnabled)
            {
                this->RDevice::getWidget()->drawData(this->vecData);
            }
            this->saveCapture();
            if(this->getExternalFrameList())
            {
                this->getExternalFrameList()->changeStreamFrame(
                            this->RDevice::getWidget()->getPixmap()
                            );
            }
        }
    }
}

void RSCANMXDev2::connect()
{
    receiver->conn(this->ip, this->port);
}

void RSCANMXDev2::disconnect()
{
    receiver->disconn();
}

bool RSCANMXDev2::checkConnected()
{
    int timeout_ms = 500;
    int check_period_ms = 50;
    while(timeout_ms > 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(check_period_ms));
        timeout_ms -= check_period_ms;
        if(receiver->isConnected())
            break;
    }
    return receiver->isConnected();
}

void RSCANMXDev2::drawFrame(int index)
{
    FrameList* frameList = this->getExternalFrameList();
    if(frameList)
    {
        FrameWidget* frame = frameList->getFrame(index);
        if(frame)
        {
            if(frameList->checkStreamable(frame))
            {
                this->streamEnabled = true;
            }
            else
            {
                this->streamEnabled = false;
                this->RDevice::getWidget()->drawData(frameList->getFrame(index)->getData());
            }

            // print frame title on diagram
            RWidgetMatrix* widget = static_cast<RWidgetMatrix*>(this->RDevice::getWidget());
            if(widget)
            {
                widget->setDiagramTitle(frame->getTitle());
            }
        }
    }
}

void RSCANMXDev2::setExternalFrameList(FrameList * frameList)
{
    this->RDevice::setExternalFrameList(frameList);
    if(frameList)
    {
        frameList->enableStream(true);
    }
}

void RSCANMXDev2::setIP(std::string ip)
{
    this->ip = ip;
}

void RSCANMXDev2::setPort(uint16_t port)
{
    this->port = port;
}

void RSCANMXDev2::displayWidget()
{
    RWidgetMatrix* widget = new RWidgetMatrix(
                nullptr,
                QSize(this->kMatrixSize, this->kMatrixSize),
                QCPRange(0, qPow(2, this->kResolution))
                );
    this->RDevice::setWidget(widget);
}

void RSCANMXDev2::initData()
{
    for(int i = 0; i < this->kMatrixSize;  i++)
    {
        QVector<int> vec;
        for(int j = 0; j < this->kMatrixSize; j++)
        {
           vec.push_back(0);
        }
        this->vecData.push_back(vec);
    }
}

void RSCANMXDev2::saveCapture()
{
    if(this->captureEnabled())
    {
        FrameList* frameList = this->getExternalFrameList();
        if(frameList)
        {
            frameList->addFrame(getWidget()->getPixmap(), this->vecData);
        }
    }
}

void RSCANMXDev2::updateData()
{
    int lineNum = 0;
    int detNumMax = 16;

    for(int i = 0; i < detNumMax; i++)
    {
        int val = this->receiver->getDetectorValue(lineNum, i);

        int x = i % this->kMatrixSize;
        int y = i / this->kMatrixSize;
        this->vecData[x][y] = val;
        //std::cout << "val " << x << ":" << y << " - " << val << std::endl;
    }



}


