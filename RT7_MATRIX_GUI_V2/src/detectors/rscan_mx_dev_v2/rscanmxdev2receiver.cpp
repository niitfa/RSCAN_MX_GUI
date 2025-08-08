#include "rscanmxdev2receiver.h"

RSCANMXDev2Receiver::RSCANMXDev2Receiver() : MessageReceiver { kMessageSize }
{}

uint32_t RSCANMXDev2Receiver::getMessageID()
{
    int res = 0;
    int addr = this->kByteMessageID;
    MessageReceiver::copyData(reinterpret_cast<char*>(&res), addr, sizeof(res));
    return res;
}

uint16_t RSCANMXDev2Receiver::getDetectorValue(int line, int detector)
{
    uint16_t res = 0;
    int addr = this->kByteDetectorOffset + line * this->kLineLength + detector;
    MessageReceiver::copyData(reinterpret_cast<char*>(&res), addr, this->kADCResolutionBytes);
    return res;
}
