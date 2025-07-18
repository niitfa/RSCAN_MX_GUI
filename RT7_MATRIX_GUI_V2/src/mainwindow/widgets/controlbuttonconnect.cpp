#include "controlbuttonstate.h"
#include "mainwindow.h"

void ControlButtonConnect::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();

    /* logic */
    bool connected = true;
    /* Connect condition */
    if(connected)
    {
        /* Show launch button */
        window->getLaunchButton()->transit(new ControlButtonStartCapture);
        window->getLaunchButton()->show();

        /* Draw "ready" LED state */
        window->getStatusLED()->drawReady();

        /* Always last executed string */
        this->getContext()->transit(new ControlButtonDisconnect);
    }
    else
    {

    }
}

void ControlButtonConnect::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setText("");
    button->setStyleSheet("* { background-color: rgb(220,220,220) }");

    /* Size */
    button->setFixedSize(this->getContext()->getSize());

    /* Icon */
    double iconScaleFactor = 0.6;
    QSize size = button->size();
    size.setWidth(static_cast<int>(size.width() * iconScaleFactor));
    size.setHeight(static_cast<int>(size.height() * iconScaleFactor));
    button->setIcon(QIcon(":/img/button_icon_connect.png"));
    button->setIconSize(size);
}
