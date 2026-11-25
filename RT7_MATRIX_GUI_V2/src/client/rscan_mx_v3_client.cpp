#include "rscan_mx_v3_client.h"
#include <string.h>
#include <iostream>

RSCANMX3Client::RSCANMX3Client(std::string ip, uint16_t port)
    : TCPClient(ip, port, kRxBufferSize, kTxBufferSize)
{
    // value sizes and offsets as it is in MCU program
    map = std::vector<ValueAddress>(RSCANMX3ValueCode::Size);
    map[RSCANMX3ValueCode::Message_Num]   = {0, 4};
    map[RSCANMX3ValueCode::HV]            = {4, 2};
    map[RSCANMX3ValueCode::Matrix_Offset] = {64, kMatrixSingleDataSize};

}

RSCANMX3Client::~RSCANMX3Client()
{}

void RSCANMX3Client::sendCommand(RSCANMX3CommandCode command, int parameter)
{
    memset(this->tx, 0, this->kTxBufferSize);
    memcpy(this->tx + 0, &command, 4); // copy command
    memcpy(this->tx + 4, &parameter, 4); // copy parameter
    TCPClient::copyToTx(this->tx, 0, this->kTxBufferSize);
}

int RSCANMX3Client::getMessageID()
{
    int res = 0;
    TCPClient::copyFromRx(&res, map[RSCANMX3ValueCode::Message_Num].offset, map[RSCANMX3ValueCode::Message_Num].size);
    return res;    
}

uint16_t RSCANMX3Client::getVoltage()
{
    uint16_t res = 0;
    TCPClient::copyFromRx(&res, map[RSCANMX3ValueCode::HV].offset, map[RSCANMX3ValueCode::HV].size);
    return res;    
}

int RSCANMX3Client::getDetectorValue(int line, int column)
{
    int res = 0;
    int addr = map[RSCANMX3ValueCode::Matrix_Offset].offset + 
        kMatrixSingleDataSize * (line + kMatrixSize * column);
    TCPClient::copyFromRx(&res, addr, map[RSCANMX3ValueCode::Matrix_Offset].size);
    return res;   
}


/*int RSCANMX3Client::readValue(RSCANDoseValueCode valueCode)
{
    int res = 0;
    if(valueCode < RSCANDoseValueCode::Size)
    {
        TCPClient::copyFromRx(&res, map[valueCode].offset, map[valueCode].size);
    }
    return res;
} */

