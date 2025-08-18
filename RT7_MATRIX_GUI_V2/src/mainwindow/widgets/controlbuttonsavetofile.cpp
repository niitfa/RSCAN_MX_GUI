#include "controlbuttonstate.h"
#include "mainwindow.h"
#include <QStatusBar>
#include <QPixmap>

void ControlButtonSaveToFile::clicked()
{
    MainWindow* window = this->getContext()->getWindow();

    if(window && window->getDevice())
    {
        // get index or FrameWidget pointer
        QString answer;
        window->getDevice()->saveLastFrameDataToFile(answer);
        window->getStatusBar()->showMessage(answer);
    }
}

void ControlButtonSaveToFile::draw()
{
    QPushButton* button = this->getContext()->getButton();
    button->setText("");
    button->setStyleSheet("* { background-color: rgb(220,220,220) }");

    /* Size */
    button->setFixedSize(this->getContext()->getSize());

    /* Icon */
    double iconScaleFactor = 0.80;
    QSize size = button->size();
    size.setWidth(static_cast<int>(size.width() * iconScaleFactor));
    size.setHeight(static_cast<int>(size.height() * iconScaleFactor));
    button->setIcon(QIcon(":/img/button_icon_save.png"));
    button->setIconSize(size);
}
