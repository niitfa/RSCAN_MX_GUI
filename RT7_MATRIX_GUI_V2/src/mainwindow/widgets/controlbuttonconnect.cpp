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

    /* Icon */
    float iconScaleFactor = 0.6;
    QSize size = button->size();
    size.setWidth(size.width() * iconScaleFactor);
    size.setHeight(size.height() * iconScaleFactor);
    button->setIcon(QIcon(":/img/button_icon_connect.png"));
    button->setIconSize(size);

    button->setCheckable(true);
    button->setChecked(false);
    button->setAutoExclusive(true);
}
