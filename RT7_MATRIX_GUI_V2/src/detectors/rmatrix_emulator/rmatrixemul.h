#ifndef RMATRIXEMUL_H
#define RMATRIXEMUL_H

#include "rdevice.h"
#include <QTime>
#include "rwidgetmatrix.h"

class RMATRIXEmul : public RDevice
{
public:
    //RMATRIXEmul(QWidget* parent = nullptr);
    RMATRIXEmul();
    ~RMATRIXEmul() override;

    //void showWidget() override;
    //void hideWidget() override;
    void update() override;
    void connect() override;
    void disconnect() override;
    bool checkConnected() override;
private:
    bool connected = false;

    // tcp connecton handler (in real device)

    // timer
    int cnt = 0;
    QTime* time = new QTime();
    const int updateDataPeriod_msec = 50;
};

#endif // RMATRIXEMUL_H
