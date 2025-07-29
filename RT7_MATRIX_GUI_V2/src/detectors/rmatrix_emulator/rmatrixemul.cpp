#include "rmatrixemul.h"
#include <QThread>
#include <QObject>
#include <iostream>

RMATRIXEmul::RMATRIXEmul() : RDevice()
{
    this->displayWidget();
    this->setUpdatePeriod(10);
    this->stopwatch->restart();
    this->initData();
}

RMATRIXEmul::~RMATRIXEmul()
{
    delete stopwatch;
}

void RMATRIXEmul::update()
{
    if(this->stopwatch->elapsed() > this->updateDataPeriod_msec)
    {
        /* emulate receiving data with 50 ms period */
        this->stopwatch->restart();


        // метод receiver->getData() у ресивера пакетов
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

void RMATRIXEmul::connect()
{
    this->connected = true;
}

void RMATRIXEmul::disconnect()
{
    this->connected = false;
}

bool RMATRIXEmul::checkConnected()
{
    QThread::msleep(500);
    return this->connected;
}

void RMATRIXEmul::drawFrame(int index)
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

void RMATRIXEmul::setExternalFrameList(FrameList * frameList)
{
    this->RDevice::setExternalFrameList(frameList);
    if(frameList)
    {
        frameList->enableStream(true);
    }
}

void RMATRIXEmul::displayWidget()
{
    RWidgetMatrix* widget = new RWidgetMatrix(
                nullptr, QSize(this->matrixSize, this->matrixSize)
                );
    this->RDevice::setWidget(widget);
}

void RMATRIXEmul::initData()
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

void RMATRIXEmul::updateData()
{
    /* emulated data */
    this->t += this->dt;
    for(int i = 0; i < this->matrixSize;  i++)
    {
        for(int j = 0; j < this->matrixSize; j++)
        {
            double f = 0.3;
            double x = static_cast<double>(i)
                    - static_cast<double>(this->matrixSize) / 2;
            double y =  static_cast<double>(j)
                    - static_cast<double>(this->matrixSize) / 2;

            double r = 3 * qSqrt(x*x + y*y) + 1e-2;
            double z = 2*x*((qCos((r + 2) * f - this->t))/r - qSin(((r + 2) * f - this->t))/r);
            int val = z * 1000000;
            this->vecData[i][j] = val;
        }
    }
}

void RMATRIXEmul::saveCapture()
{
    if(this->captureEnabled())
    {
        FrameList* frameList = this->getExternalFrameList();
        if(frameList)
        {
            frameList->addFrame(getWidget()->getPixmap(), this->vecData);
        }
        // сохранить данные фрейма с индексом

    }
}
