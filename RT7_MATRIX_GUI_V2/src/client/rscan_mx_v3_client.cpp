#include "rscan_mx_v3_client.h"
#include <string.h>
#include <iostream>

RSCANMX3Client::RSCANMX3Client(std::string ip, uint16_t port)
    : TCPClient(ip, port, kRxBufferSize, kTxBufferSize)
{
    memset(rx_upd, 0, kRxBufferSize);
    // value sizes and offsets as it is in MCU program
    map = std::vector<ValueAddress>(RSCANMX3ValueCode::Size);
    map[RSCANMX3ValueCode::Message_Num]   = {0, 4};
    map[RSCANMX3ValueCode::HV]            = {4, 2};
    map[RSCANMX3ValueCode::Matrix_Offset] = {64, kMatrixSingleDataSize};

    std::function<void()> f(std::bind(&RSCANMX3Client::msgRecvCb, this));
    setMessageReceivedCallback(f);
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

/*int RSCANMX3Client::getDetectorValue(int line, int column)
{
    int res = 0;
    //int addr = map[RSCANMX3ValueCode::Matrix_Offset].offset +
     //   kMatrixSingleDataSize * (line + kMatrixSize * column);

    int addr = map[RSCANMX3ValueCode::Matrix_Offset].offset +
         kMatrixSingleDataSize * (line + kMatrixSize * column);

    //TCPClient::copyFromRx(&res, addr, map[RSCANMX3ValueCode::Matrix_Offset].size);
    TCPClient::copyFromRx((uint8_t*)&res, addr + 1, 1);
    TCPClient::copyFromRx((uint8_t*)&res + 1, addr + 0, 1);

    //memcpy((uint8_t*)&res + 0, rx_upd + addr + 1, 1);
    //memcpy((uint8_t*)&res + 1, rx_upd + addr + 0, 1);

    return res;
} */


int RSCANMX3Client::getDetectorValue(int index)
{
    int res = 0;
    int test_cells = 7;
    int addr = map[RSCANMX3ValueCode::Matrix_Offset].offset +
         kMatrixSingleDataSize * (index + test_cells);

    //TCPClient::copyFromRx(&res, addr, map[RSCANMX3ValueCode::Matrix_Offset].size);
    TCPClient::copyFromRx((uint8_t*)&res, addr + 1, 1);
    TCPClient::copyFromRx((uint8_t*)&res + 1, addr + 0, 1);

    //memcpy((uint8_t*)&res + 0, rx_upd + addr + 1, 1);
    //memcpy((uint8_t*)&res + 1, rx_upd + addr + 0, 1);

    return res;
}



void RSCANMX3Client::msgRecvCb()
{
   // TCPClient::copyFromRx(rx_upd, 0, kRxBufferSize);
    std::cout << "RSCANMX3Client::msgRecvCb(): "
              << "dt: " << getLastUpdatePeriodMicroseconds()
              << "\tid: " << getMessageID()
              << "\tcell 0: " << getDetectorValue(0) << std::endl;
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

