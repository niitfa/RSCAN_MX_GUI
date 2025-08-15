#ifndef RDEVICE_H
#define RDEVICE_H

#include <QWidget>
#include <QListWidget>
#include <QTimer>
#include "framelist.h"
#include "rwidget.h"

/* abstract base for all detector types */

class RDevice
{
public:
    RDevice();
    virtual ~RDevice();

    /* interface */
    virtual void connect() = 0;
    virtual void disconnect() = 0;
    virtual bool checkConnected() = 0;
    virtual void update() = 0;
    virtual void drawFrame(int index);
    virtual bool saveLastFrameDataToFile(const QString& filename = "");

    /* other */
public:
    void setUpdatePeriod(int period_ms);
    int getUpdatePeriod();
    RWidget* getWidget();
    virtual void setExternalFrameList(FrameList*);
    FrameList* getExternalFrameList();
    void startCapture();
    void stopCapture();

protected:
    void setWidget(RWidget*);
    bool captureEnabled();
    int getLastDrawnFrameIndex();
private:
    bool isCaptureEnabled = false;
    FrameList* frameList = nullptr;
    RWidget* rwidget = nullptr;
    int updatePeriod = 100;
    int lastDrawnFrameIndex = 0;
};

#endif // RDEVICE_H
