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
    RWidgetMatrix* widget = new RWidgetMatrix(nullptr);
    int size = 41;
    widget->setSize(size, size);
    this->RDevice::setWidget(widget);

    setUpdatePeriod(10);
    this->time->restart();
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

        //std::cout << "RMATRIXEmul::update " << this->cnt++ << std::endl;

        // метод receiver->getData() у ресивера пакетов
        // метод widget->drawData(const QVector<QVector<int>> & data) у кастомного виджета
        // нужна иерархия кастомных виджетов RWidget : public QWidget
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
