#ifndef RDEVICE_H
#define RDEVICE_H

#include <QWidget>
#include "rwidget.h"

/* abstract base for all detector types */

class RDevice
{
public:
    //RDevice(QWidget* parent = nullptr);
    RDevice();
    virtual ~RDevice();

    /* interface */
    //virtual void showWidget() = 0;
   // virtual void hideWidget() = 0;
    virtual void update() = 0;
    virtual void connect() = 0;
    virtual void disconnect() = 0;
    virtual bool checkConnected() = 0;
    /* сохранить фрейм */
    // QPixmap getFrameImage() = 0;

    virtual void setUpdatePeriod(int period_ms);
    virtual int getUpdatePeriod();
    //void setParent(QWidget*);
    //QWidget* getParent();
    RWidget* getWidget();
protected:
    void setWidget(RWidget*);
private:
    RWidget* rwidget = nullptr;
    //QWidget* parent = nullptr;
    int updatePeriod = 100;
};

#endif // RDEVICE_H
