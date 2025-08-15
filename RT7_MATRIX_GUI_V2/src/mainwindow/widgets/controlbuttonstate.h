#ifndef CONTROLBUTTONSTATE_H
#define CONTROLBUTTONSTATE_H

#include "controlbutton.h"
#include <iostream>

class ControlButtonState
{
public:
    virtual ~ControlButtonState() = default;
    virtual void clicked() = 0;
    virtual void draw() = 0;

    void setContext(ControlButton* context)
    {
        this->context = context;
    }
    ControlButton* getContext()
    {
        return this->context;
    }
private:
    ControlButton* context = nullptr;
};


// derived states
class ControlButtonConnect : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};

class ControlButtonDisconnect : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};

class ControlButtonStartCapture : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};

class ControlButtonPauseCapture : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};

class ControlButtonSettings : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};

class ControlButtonSaveToFile : public ControlButtonState
{
public:
    void clicked() override;
    void draw() override;
};


#endif // CONTROLBUTTONSTATE_H
