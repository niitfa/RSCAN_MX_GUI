#ifndef RFAKE_H
#define RFAKE_H

#include "rdevice.h"

class RFAKE : public RDevice
{
public:
    RFAKE();
    ~RFAKE() override;

    void update() override;
    void connect() override;
    void disconnect() override;
    bool checkConnected() override;
private:
    bool connected = false;
};

#endif // RFAKE_H
