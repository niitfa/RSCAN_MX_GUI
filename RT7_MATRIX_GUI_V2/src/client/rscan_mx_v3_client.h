#ifndef RSCAN_MX_V3_CLIENT_H
#define RSCAN_MX_V3_CLIENT_H

#include "tcp_client.h"
#include <vector>


// command list and sequence as it is in MCU program
enum RSCANMX3CommandCode
{
    Empty = 0x00000000l,
    Disable_HV = 0x01,
    Enable_HV = 0x02,
};

// value list and sequence as it is in MCU program
enum RSCANMX3ValueCode
{
   	Message_Num,
	HV,
	Matrix_Offset,
	Size 
};

class RSCANMX3Client : public TCPClient
{
    static const int kRxBufferSize = 3426;
    static const int kTxBufferSize = 8;

    static const int kMatrixSingleDataSize = 2;
    static const int kMatrixSize = 11;

    struct ValueAddress
    {
        uint32_t offset;
        uint32_t size;
    };

    std::vector<ValueAddress> map;
    uint8_t tx[kTxBufferSize];

    uint8_t rx_upd[kRxBufferSize];

public:
    RSCANMX3Client(std::string ip, uint16_t port);
    ~RSCANMX3Client();
    void sendCommand(RSCANMX3CommandCode command, int parameter = 0);
    int  getMessageID();
    uint16_t getVoltage();
    //int getDetectorValue(int line, int column);
    int getDetectorValue(int index);
    //int readValue(RSCANMX3ValueCode valueCode);
private:
    void msgRecvCb();

};

#endif

