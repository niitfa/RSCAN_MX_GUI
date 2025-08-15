#include "controlbuttonstate.h"
#include "mainwindow.h"
#include "detectornames.h"

void ControlButtonConnect::clicked()
{
    MainWindow* window = this->getContext()->getWindow();

    /* logic */
    window->setDevice(DetectorNames::createSelectedDevice());
    window->getDevice()->connect();

    /* Connect condition */
    if(window->getDevice()->checkConnected())
    {
        /* Show launch button */
        window->getLaunchButton()->transit(new ControlButtonStartCapture);
        window->getLaunchButton()->show();

        window->getSaveToFileButton()->transit(new ControlButtonSaveToFile);
        window->getSaveToFileButton()->show();

        /* Draw "ready" LED state */
        window->getStatusLED()->drawReady();

        /* Always last executed string */
        this->getContext()->transit(new ControlButtonDisconnect);
    }
    else
    {
        /* disconnect previous */
        window->getDevice()->disconnect();

        /* draw error LED */
        window->getStatusLED()->drawError();

        /* Set fake */
        window->setDevice(DetectorNames::createFakeDevice());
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
