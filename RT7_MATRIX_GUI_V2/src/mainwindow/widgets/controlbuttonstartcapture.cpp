#include "controlbuttonstate.h"
#include <iostream>

void ControlButtonStartCapture::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();
    /* logic */

    this->getContext()->transit(new ControlButtonPauseCapture);
}

void ControlButtonStartCapture::draw()
{
     QPushButton* button = this->getContext()->getButton();
     button->setStyleSheet("* { background-color: rgb(100,200,100) }");
}
