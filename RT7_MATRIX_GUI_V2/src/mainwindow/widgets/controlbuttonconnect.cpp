#include "controlbuttonstate.h"
#include <iostream>

void ControlButtonConnect::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();
    /* logic */

    this->getContext()->transit(new ControlButtonStartCapture);
}

void ControlButtonConnect::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setStyleSheet("* { background-color: rgb(200,200,200) }");
}
