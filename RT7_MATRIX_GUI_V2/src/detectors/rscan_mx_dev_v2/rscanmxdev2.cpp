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
        //std::cout << "currentID: " << currentID << std::endl;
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
                QSize(this->matrixSize, this->matrixSize),
                QCPRange(0, qPow(2, 24))
                );
    this->RDevice::setWidget(widget);
}

void RSCANMXDev2::initData()
{
    for(int i = 0; i < this->matrixSize;  i++)
    {
        QVector<int> vec;
        for(int j = 0; j < this->matrixSize; j++)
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
    
}


