#include "framewidget.h"
#include "ui_framewidget.h"
#include <QPalette>
#include <QPixmap>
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
        ui->label_frameTime->setText(this->getTimeString());
    }
}

void FrameWidget::setTitle(const QString &title)
{
    this->title = title;
    QPalette palette;
    palette.setColor(QPalette::Text, this->numTextColor);
    ui->label_frameNum->setPalette(palette);
    ui->label_frameNum->setText(title);
}

void FrameWidget::setData(const QVector<QVector<int> > &data)
{
    this->data = QVector<QVector<int>>(data);
}

const QVector<QVector<int>>& FrameWidget::getData() const
{
    return this->data;
}

QString FrameWidget::getTitle()
{
    return this->title;
}

QString FrameWidget::getTimeString()
{
    // hour
    QString hourStr = QString::number(this->time->hour());
    if(this->time->hour() < 10) hourStr = QString("0") + hourStr;

    // minute
    QString minStr = QString::number(this->time->minute());
    if(this->time->minute() < 10) minStr = QString("0") + minStr;

    // second
    QString secStr = QString::number(this->time->second());
    if(this->time->second() < 10) secStr = QString("0") + secStr;

    // millisecond
    QString msecStr = QString::number(this->time->msec());
    if(this->time->msec() < 100) msecStr = QString("0") + msecStr;
    if(this->time->msec() < 10) msecStr = QString("0") + msecStr;

    return QString(hourStr + ":" + minStr + ":" + secStr + "." + msecStr);
}

QTime *FrameWidget::getTime()
{
    return this->time;
}

QDate *FrameWidget::getDate()
{
    return &this->date;
}
