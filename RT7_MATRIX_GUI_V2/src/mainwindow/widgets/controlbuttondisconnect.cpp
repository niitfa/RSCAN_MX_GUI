#include "controlbuttonstate.h"
#include "mainwindow.h"

void ControlButtonDisconnect::clicked()
{
    QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();

    /* logic */

    /* Hide launch button */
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
    button->setStyleSheet("* { background-color: rgb(220,220,220) }");

    /* Icon */
    float iconScaleFactor = 0.6;
    QSize size = button->size();
    size.setWidth(size.width() * iconScaleFactor);
    size.setHeight(size.height() * iconScaleFactor);
    button->setIcon(QIcon(":/img/button_icon_connect.png"));
    button->setIconSize(size);


    button->setCheckable(true);
    button->setChecked(true);
    button->setAutoExclusive(true);
}
