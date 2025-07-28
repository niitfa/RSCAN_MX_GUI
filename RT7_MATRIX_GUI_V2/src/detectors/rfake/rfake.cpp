#include "rfake.h"

RFAKE::RFAKE() : RDevice ()
{
    setUpdatePeriod(1000);
}

RFAKE::~RFAKE()
{
}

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

