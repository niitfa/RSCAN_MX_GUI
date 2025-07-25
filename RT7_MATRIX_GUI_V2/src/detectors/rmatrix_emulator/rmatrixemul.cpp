#include "rmatrixemul.h"
#include <QThread>
#include <QObject>
#include <iostream>

/*RMATRIXEmul::RMATRIXEmul(QWidget* parent) : RDevice(parent)
{
    this->RDevice::setWidget(new RWidgetMatrix(nullptr));

    setUpdatePeriod(10);
    this->time->restart();
} */

RMATRIXEmul::RMATRIXEmul() : RDevice()
{
    this->displayWidget();
    setUpdatePeriod(10);
    this->time->restart();
    this->initData();
}

RMATRIXEmul::~RMATRIXEmul()
{
    delete time;
}

/*void RMATRIXEmul::showWidget()
{
    RWidget* rwid = this->RDevice::getWidget();
    if(rwid)
    {
        //rwid->setGeometry( getParent()->geometry() );
        rwid->show();
        QVector<QVector<int>> plug;
        rwid->drawData(plug);
    }
} */

/* void RMATRIXEmul::hideWidget()
{
    this->RDevice::getWidget()->hide();
} */

void RMATRIXEmul::update()
{
    if(this->time->elapsed() > this->updateDataPeriod_msec)
    {
        /* emulate receiving data with 50 ms
        (this->updateDataPeriod_msec) period */
        this->time->restart();

        // метод receiver->getData() у ресивера пакетов
        this->updateData();
        this->RDevice::getWidget()->drawData(this->vecData);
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

void RMATRIXEmul::displayWidget()
{
    RWidgetMatrix* widget = new RWidgetMatrix(
                nullptr,
                QSize(this->matrixSize, this->matrixSize));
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
