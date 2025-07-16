#include "controlbuttonstate.h"
#include <iostream>

void ControlButtonPauseCapture::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();
    /* logic */

    this->getContext()->transit(new ControlButtonStartCapture);
}

void ControlButtonPauseCapture::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setStyleSheet("* { background-color: rgb(100,200,200) }");
}
