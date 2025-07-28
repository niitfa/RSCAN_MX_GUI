#ifndef RDEVICE_H
#define RDEVICE_H

#include <QWidget>
#include <QListWidget>
#include "framelist.h"
#include "rwidget.h"

/* abstract base for all detector types */

class RDevice
{
public:
    RDevice();
    virtual ~RDevice();

    /* interface */
    virtual void update() = 0;
    virtual void connect() = 0;
    virtual void disconnect() = 0;
    virtual bool checkConnected() = 0;

    void setUpdatePeriod(int period_ms);
    int getUpdatePeriod();
    RWidget* getWidget();
    void setExternalFrameList(FrameList*);
    void startCapture();
    void stopCapture();
protected:
    FrameList* getExternalFrameList();
    void setWidget(RWidget*);
    bool captureEnabled();
private:
    bool isCaptureEnabled = false;
    FrameList* frameList = nullptr;
    RWidget* rwidget = nullptr;
    int updatePeriod = 100;
};

#endif // RDEVICE_H
