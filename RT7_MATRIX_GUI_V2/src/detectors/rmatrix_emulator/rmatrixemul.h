#ifndef RMATRIXEMUL_H
#define RMATRIXEMUL_H

#include "rdevice.h"
#include <QTime>
#include "rwidgetmatrix.h"

/*
 * to do:
 * 1) как лучше вытащить QPixmap из снимка (и данные)
 * 2) нормировка цветовой шкалы и поступающих данных
 * 3) список - 1 снимок "Трансляция" с обновляющейся иконкой
 */

class RMATRIXEmul : public RDevice
{
public:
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
    const int matrixSize = 41;

    double t = 0;
    double dt = 0.2;
    QVector<QVector<int>> vecData;
private:
    void displayWidget();
    void initData();
    void updateData();
};

#endif // RMATRIXEMUL_H
