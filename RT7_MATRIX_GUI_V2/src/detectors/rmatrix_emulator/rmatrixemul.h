#ifndef RMATRIXEMUL_H
#define RMATRIXEMUL_H

#include "rdevice.h"

class RMATRIXEmul : public RDevice
{
public:
    RMATRIXEmul(QWidget* parent = nullptr);
    ~RMATRIXEmul() override;

    void showWidget() override;
    void hideWidget() override;
    void update() override;
    void connect() override;
    void disconnect() override;
    bool checkConnected() override;
private:
    bool connected = false;

    int cnt = 0;

};

#endif // RMATRIXEMUL_H
