#ifndef RMATRIXEMUL_H
#define RMATRIXEMUL_H

#include "rdevice.h"
#include <QTime>
#include "rwidgetmatrix.h"

class RMATRIXEmul : public RDevice
{
public:
    RMATRIXEmul();
    ~RMATRIXEmul() override;

    void update() override;
    void connect() override;
    void disconnect() override;
    bool checkConnected() override;
    void drawFrame(int index) override;
    void saveLastFrameDataToFile(QString& answer) override;
    void setExternalFrameList(FrameList*) override;
private:
    bool connected = false;
    int cnt = 0;
    QTime* stopwatch = new QTime();
    const int updateDataPeriod_msec = 50;
    const int matrixSize = 41;

    double t = 0;
    double dt = 0.2;
    QVector<QVector<int>> vecData;

    bool streamEnabled = true;
private:
    void displayWidget();
    void initData();
    void updateData();
    void saveCapture();
    QString createFilename(FrameWidget*);
    QString qStringFromInt(int num, int numMinimumLength = 0);
    bool writeFrameDataToFile(FrameWidget* frame, QFile* file);
    QString getFilePath();
};

#endif // RMATRIXEMUL_H
