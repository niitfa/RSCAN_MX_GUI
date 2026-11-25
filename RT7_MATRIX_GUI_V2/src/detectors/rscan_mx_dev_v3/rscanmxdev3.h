#ifndef RSCANMXDEV3_H
#define RSCANMXDEV3_H

#include "rdevice.h"
#include <QTime>
#include "rwidgetmatrix.h"
#include "rscanmxdev2receiver.h"
#include "rscan_mx_v3_client.h"

class RSCANMXDev3 : public RDevice
{
public:
    RSCANMXDev3();
    ~RSCANMXDev3() override;

    void update() override;
    void connect() override;
    void disconnect() override;
    bool checkConnected() override;
    void drawFrame(int index) override;
    void setExternalFrameList(FrameList*) override;
    void saveLastFrameDataToFile(QString& answer) override;

    void setIP(std::string ip);
    void setPort(uint16_t port);
private:
    bool connected = false;
    const int kMatrixSize = 11;
    const int kResolution = 16;

    QVector<QVector<int>> vecData;
    bool streamEnabled = true;

    //RSCANMXDev2Receiver* receiver = new RSCANMXDev2Receiver();
    RSCANMX3Client* client = new RSCANMX3Client("127.0.0.1", 22250);
    
    uint32_t msgID = 0;

    std::string ip;
    uint16_t port;
private:
    void displayWidget();
    void initData();
    void saveCapture();
    void updateData();

    QString createFilename(FrameWidget*);
    QString qStringFromInt(int num, int numMinimumLength = 0);
    bool writeFrameDataToFile(FrameWidget* frame, QFile* file);
    QString getFilePath();
};

#endif // RSCANMXDEV2_H
