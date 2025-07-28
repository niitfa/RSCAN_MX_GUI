#include "controlbuttonstate.h"
#include "mainwindow.h"
#include "detectornames.h"
#include <QSizePolicy>

void ControlButtonDisconnect::clicked()
{
    MainWindow* window = this->getContext()->getWindow();

    /* logic */
    if(window->getDevice())
    {
        // clear
        window->getDevice()->getExternalFrameList()->enableStream(false); // to clear stream widget
        window->getDevice()->getExternalFrameList()->clearAll();
        window->getDevice()->disconnect();
    }
    window->setDevice(DetectorNames::createFakeDevice());

    /* Hide launch button */
    QSizePolicy policy;
    policy.setRetainSizeWhenHidden(true);
    window->getLaunchButton()->getButton()->setSizePolicy(policy);
    window->getLaunchButton()->hide();

    /* Draw "no data" LED state */
    window->getStatusLED()->drawNoData();

    /* Always last string */
    this->getContext()->transit(new ControlButtonConnect);
}

void ControlButtonDisconnect::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setText("");
    button->setStyleSheet("* { background-color: rgb(170,170,170) }");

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
