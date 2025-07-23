#include "rmatrixemul.h"
#include <QThread>
#include <QObject>
#include <iostream>

RMATRIXEmul::RMATRIXEmul(QWidget* parent) : RDevice(parent)
{
    setUpdatePeriod(500);
}

RMATRIXEmul::~RMATRIXEmul()
{
}

void RMATRIXEmul::showWidget()
{

}

void RMATRIXEmul::hideWidget()
{

}

void RMATRIXEmul::update()
{
    std::cout << "RMATRIXEmul::update " << this->cnt++ << std::endl;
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
