#include "controlbuttonstate.h"
#include "mainwindow.h"
#include <QPixmap>

void ControlButtonStartCapture::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();

    /* logic */
    window->getDevice()->getExternalFrameList()->clearAll();
    window->getDevice()->drawFrame(0);
    window->getDevice()->startCapture();

    /* Draw "process" LED state */
    window->getStatusLED()->drawProcess();

    /* Always last string */
    this->getContext()->transit(new ControlButtonPauseCapture);
}

void ControlButtonStartCapture::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setText("");
    button->setStyleSheet("* { background-color: rgb(220,220,220) }");

    /* Size */
    button->setFixedSize(this->getContext()->getSize());

    /* Icon */
    double iconScaleFactor = 0.50;
    QSize size = button->size();
    size.setWidth(static_cast<int>(size.width() * iconScaleFactor));
    size.setHeight(static_cast<int>(size.height() * iconScaleFactor));
    button->setIcon(QIcon(":/img/button_icon_start.png"));
    button->setIconSize(size);
}
