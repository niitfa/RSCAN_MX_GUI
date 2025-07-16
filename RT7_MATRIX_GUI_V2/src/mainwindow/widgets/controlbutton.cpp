#include "controlbutton.h"
#include "controlbuttonstate.h"

ControlButton::ControlButton(MainWindow* window, QPushButton* pushButton, ControlButtonState* state)
    : window { window }, pushButton { pushButton }
{
    this->transit(state);
}

ControlButton::~ControlButton()
{
    delete this->state;
}

void ControlButton::clicked()
{
    if(this->state)
    {
        this->state->clicked();
    }
}

void ControlButton::draw()
{
    if(this->state)
    {
        this->state->draw();
    }
}

void ControlButton::transit(ControlButtonState* state)
{
    if(this->state)
    {
        delete this->state;
    }

    if(state)
    {
        this->state = state;
        this->state->setContext(this);
        this->state->draw();
    }
}

QPushButton* ControlButton::getButton()
{
    return this->pushButton;
}

MainWindow* ControlButton::getWindow()
{
    return this->window;
}
