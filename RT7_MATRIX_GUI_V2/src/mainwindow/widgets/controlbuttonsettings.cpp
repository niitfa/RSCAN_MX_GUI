#include "controlbuttonstate.h"
#include "mainwindow.h"
#include <QPixmap>

void ControlButtonSettings::clicked()
{
    //QPushButton* button = this->getContext()->getButton();
    MainWindow* window = this->getContext()->getWindow();

    /* logic */
    window->getSettingsWindow()->show();
}

void ControlButtonSettings::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setText("");
    button->setStyleSheet("* { background-color: rgb(220,220,220) }");

    /* Size */
    button->setFixedSize(this->getContext()->getSize());

    /* Icon */
    double iconScaleFactor = 0.70;
    QSize size = button->size();
    size.setWidth(static_cast<int>(size.width() * iconScaleFactor));
    size.setHeight(static_cast<int>(size.height() * iconScaleFactor));
    button->setIcon(QIcon(":/img/button_icon_settings.png"));
    button->setIconSize(size);
}
