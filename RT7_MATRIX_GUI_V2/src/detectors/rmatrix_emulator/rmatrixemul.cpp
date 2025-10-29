#include "rmatrixemul.h"
#include <QThread>
#include <QObject>
#include <iostream>
#include <QtMath>
#include <QDebug>
#include <QDir>

RMATRIXEmul::RMATRIXEmul() : RDevice()
{
    this->displayWidget();
    this->setUpdatePeriod(10);
    this->stopwatch->restart();
    this->initData();
}

RMATRIXEmul::~RMATRIXEmul()
{
    delete stopwatch;
}

void RMATRIXEmul::update()
{
    if(this->stopwatch->elapsed() > this->updateDataPeriod_msec)
    {
        /* emulate receiving data with 50 ms period */
        this->stopwatch->restart();


        // метод receiver->getData() у ресивера пакетов
        this->updateData();


        if(this->RDevice::getWidget() && this->streamEnabled)
        {
            this->RDevice::getWidget()->drawData(this->vecData);
        }

        this->saveCapture();

        if(this->getExternalFrameList())
        {
            this->getExternalFrameList()->changeStreamFrame(
                        this->RDevice::getWidget()->getPixmap()
                        );
        }
    }
}

void RMATRIXEmul::connect()
{
    this->connected = true;
}

void RMATRIXEmul::disconnect()
{
    this->connected = false;
}

bool RMATRIXEmul::checkConnected()
{
    QThread::msleep(500);
    return this->connected;
}

void RMATRIXEmul::drawFrame(int index)
{
    this->RDevice::drawFrame(index);
    FrameList* frameList = this->getExternalFrameList();
    if(frameList)
    {
        FrameWidget* frame = frameList->getFrame(index);
        if(frame)
        {
            if(frameList->checkStreamable(frame))
            {
                this->streamEnabled = true;
            }
            else
            {
                this->streamEnabled = false;
                this->RDevice::getWidget()->drawData(frameList->getFrame(index)->getData());
            }

            // print frame title on diagram
            RWidgetMatrix* widget = static_cast<RWidgetMatrix*>(this->RDevice::getWidget());
            if(widget)
            {
                widget->setDiagramTitle(frame->getTitle());
            }
        }
    }
}

void RMATRIXEmul::saveLastFrameDataToFile(QString& answer)
{
    if(this->getExternalFrameList())
    {
        int index = this->getLastDrawnFrameIndex();
        FrameWidget* frame = this->getExternalFrameList()->getFrame(index);
        if(frame)
        {
            QString fname = this->createFilename(frame);
            QString path = this->getFilePath();
            QFile file (path + fname);

            if(!QDir(path).exists()) { QDir().mkdir(path); }

            if(this->writeFrameDataToFile(frame, &file))
            {
                answer = "Сохранено: " + path + fname;
            }
            else
            {
                answer = "Ошибка сохранения снимка.";
            }
        }
    }
}


void RMATRIXEmul::setExternalFrameList(FrameList * frameList)
{
    this->RDevice::setExternalFrameList(frameList);
    if(frameList)
    {
        frameList->enableStream(true);
    }
}

void RMATRIXEmul::displayWidget()
{
    RWidgetMatrix* widget = new RWidgetMatrix(
                nullptr,
                QSize(this->matrixSize, this->matrixSize),
                QCPRange(0, qPow(2, 24))
                );
    this->RDevice::setWidget(widget);
}

void RMATRIXEmul::initData()
{
    for(int i = 0; i < this->matrixSize;  i++)
    {
        QVector<int> vec;
        for(int j = 0; j < this->matrixSize; j++)
        {
           vec.push_back(0);
        }
        this->vecData.push_back(vec);
    }
}

void RMATRIXEmul::updateData()
{
    /* emulated data */
    this->t += this->dt;
    for(int i = 0; i < this->matrixSize;  i++)
    {
        for(int j = 0; j < this->matrixSize; j++)
        {
            double f = 0.3;
            double x0 = static_cast<double>(this->matrixSize) / 2;
            double y0 = static_cast<double>(this->matrixSize) / 2;
            double x = static_cast<double>(i) - x0;
            double y =  static_cast<double>(j) - y0;

            double max = qPow(2, 24);
            double x_mean_range = 10;
            double y_mean_range = 10;
            double x_mean = x_mean_range * qCos(t);
            double y_mean = y_mean_range * qSin(t);
            double sigma = 2;

            //double r = qSqrt(x*x + y*y);
            double r = qSqrt((x - x_mean)*(x - x_mean) + (y - y_mean)*(y - y_mean));
            double z = max * (qExp(-(qPow(r/sigma, 2)/2))) ;
            this->vecData[i][j] = static_cast<int>(z);
        }
    }
}

void RMATRIXEmul::saveCapture()
{
    if(this->captureEnabled())
    {
        FrameList* frameList = this->getExternalFrameList();
        if(frameList)
        {
            frameList->addFrame(getWidget()->getPixmap(), this->vecData);
        }
    }
}

QString RMATRIXEmul::createFilename(FrameWidget * frame)
{
    if(frame)
    {
        int year = frame->getDate()->year();
        int month = frame->getDate()->month();
        int day = frame->getDate()->day();
        int hour = frame->getTime()->hour();
        int minute = frame->getTime()->minute();
        int second = frame->getTime()->second();
        int millisecond = frame->getTime()->msec();
        QString title = frame->getTitle();

        QString str;
        str += this->qStringFromInt(year, 4);
        str += "-";
        str += this->qStringFromInt(month, 2);
        str += "-";
        str += this->qStringFromInt(day, 2);
        str += "-";
        str += this->qStringFromInt(hour, 2);
        str += ":";
        str += this->qStringFromInt(minute, 2);
        str += ":";
        str += this->qStringFromInt(second, 2);
        str += "-";
        str += this->qStringFromInt(millisecond, 3);
        str += " (" + title + ")";

        str += ".csv";

        return str;
    }
    return QString();
}

QString RMATRIXEmul::qStringFromInt(int num, int numMinimumLength)
{
    if(numMinimumLength)
    {
        int numCopy = num;
        int numLength = 1;
        while((numCopy /= 10)) { numLength++; }
        numLength = qMax(numLength, numMinimumLength);

        QString res;
        int div = static_cast<int>(qPow(10, numLength - 1));
        for(int i = 0; i < numLength; i++)
        {
            int digit = num / div;
            res += QString::number(digit);
            num %= div;
            div /= 10;
        }
        return res;
    }
    return QString::number(num);
}

bool RMATRIXEmul::writeFrameDataToFile(FrameWidget *frame, QFile *file)
{
    if(!frame->getData().isEmpty())
    {
        if(file->open(QIODevice::ReadWrite))
        {
            QTextStream stream(file);
            int i_max = frame->getData().size();
            int j_max = 0;
            if(i_max)
            {
                j_max = frame->getData().at(0).size();
            }

            for(int i = 0; i < i_max ; i++)
            {
                for(int j = 0; j < j_max; j++)
                {
                    stream << frame->getData().at(i).at(j) << ",";
                }
                stream << endl;
            }
            file->close();
            return true;
        }
    }
    return false;
}

QString RMATRIXEmul::getFilePath()
{
    return QDir::currentPath() + QString("/scans/");
}
