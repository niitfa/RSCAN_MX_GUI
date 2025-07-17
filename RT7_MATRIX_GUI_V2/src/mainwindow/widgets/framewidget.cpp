#include "framewidget.h"
#include "ui_framewidget.h"
#include <QPalette>
#include <QPixmap>
#include <QPainter>
#include <QRect>
#include <iostream>


FrameWidget::FrameWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FrameWidget)
{
    ui->setupUi(this);
    ui->label_image->setText("");
    ui->label_image->setScaledContents(true);

    this->pixmap = new QPixmap();
    this->time = new QTime();
}

FrameWidget::~FrameWidget()
{
    delete ui;
    delete pixmap;
    delete time;
}

void FrameWidget::setPixmap(const QPixmap& pixmap)
{
    if(this->pixmap)
    {
        *(this->pixmap) = pixmap;
    }
    ui->label_image->setPixmap(pixmap);
}

void FrameWidget::setTime(const QTime& time)
{
    if(this->time)
    {
        *(this->time) = time;
        QPalette palette;
        palette.setColor(QPalette::Text, this->timeTextColor);
        ui->label_frameTime->setPalette(palette);
        ui->label_frameTime->setText(
                    QString::number(this->time->hour()) + ":" +
                    QString::number(this->time->minute()) + ":" +
                    QString::number(this->time->second()) + "." +
                    QString::number(this->time->msec())
                                    );
    }
}

void FrameWidget::setNumber(const int& num)
{
    this->num = num;
    QPalette palette;
    palette.setColor(QPalette::Text, this->numTextColor);
    ui->label_frameNum->setPalette(palette);
    ui->label_frameNum->setText("Снимок №" + QString::number(this->num));
}
