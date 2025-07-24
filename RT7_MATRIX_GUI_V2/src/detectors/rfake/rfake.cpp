#include "rfake.h"

/*RFAKE::RFAKE(QWidget* parent) : RDevice (parent)
{
    setUpdatePeriod(1000);
} */

RFAKE::RFAKE() : RDevice ()
{
    setUpdatePeriod(1000);
}

RFAKE::~RFAKE()
{
}

/*void RFAKE::showWidget()
{
} */

/*void RFAKE::hideWidget()
{
} */

void RFAKE::update()
{
}

void RFAKE::connect()
{
    this->connected = true;
}

void RFAKE::disconnect()
{
    this->connected = false;
}

bool RFAKE::checkConnected()
{
    return this->connected;
}

