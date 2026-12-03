#include "rscanmxdev3.h"
#include <QThread>
#include <QObject>
#include <iostream>
#include <QtMath>

RSCANMXDev3::RSCANMXDev3() : RDevice()
{
    this->displayWidget();
    this->setUpdatePeriod(10);
    this->initData();
}

RSCANMXDev3::~RSCANMXDev3()
{
    //delete receiver;
    delete client;
}

void RSCANMXDev3::update()
{
    //if(this->receiver)
    if(this->client)
    {
        //uint32_t currentID = this->receiver->getMessageID();
        uint32_t currentID = this->client->getMessageID();
        if(currentID > this->msgID)
        {
            //std::cout << "RSCANMXDev3::update(): " << currentID <<std::endl;
            if((currentID - this->msgID) > 1)
            {
                std::cout << "RSCANMXDev3::update(): skipped " << currentID - msgID - 1 <<std::endl;
            }
            this->msgID = currentID;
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
}

void RSCANMXDev3::connect()
{
    //receiver->conn(this->ip, this->port);
    if(client)
    {
        client->setIP(this->ip);
        client->setPort(this->port);
        client->setVerbose(true);
        client->start();
    }
}

void RSCANMXDev3::disconnect()
{
    //receiver->disconn();
    if(client)
    {
        client->stop();
    }
}

bool RSCANMXDev3::checkConnected()
{
    int timeout_ms = 3000;
    int check_period_ms = 500;
    while(timeout_ms > 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(check_period_ms));
        timeout_ms -= check_period_ms;
        //if(receiver->isConnected())
        if(client->isConnected())
            break;
    }
    //return receiver->isConnected();
    return client->isConnected();
}

void RSCANMXDev3::drawFrame(int index)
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

void RSCANMXDev3::setExternalFrameList(FrameList * frameList)
{
    this->RDevice::setExternalFrameList(frameList);
    if(frameList)
    {
        frameList->enableStream(true);
    }
}

void RSCANMXDev3::saveLastFrameDataToFile(QString& answer)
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

void RSCANMXDev3::setIP(std::string ip)
{
    this->ip = ip;
}

void RSCANMXDev3::setPort(uint16_t port)
{
    this->port = port;
}

void RSCANMXDev3::displayWidget()
{
    RWidgetMatrix* widget = new RWidgetMatrix(
                nullptr,
                QSize(this->kMatrixSize, this->kMatrixSize),
                QCPRange(0, qPow(2, this->kResolution))
                );
    this->RDevice::setWidget(widget);
}

void RSCANMXDev3::initData()
{
    for(int i = 0; i < this->kMatrixSize;  i++)
    {
        QVector<int> vec;
        for(int j = 0; j < this->kMatrixSize; j++)
        {
           vec.push_back(0);
        }
        this->vecData.push_back(vec);
    }
}

void RSCANMXDev3::saveCapture()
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

void RSCANMXDev3::updateData()
{
    /*for(int i = 0; i < detNumMax; i++)
    {
        int val = this->receiver->getDetectorValue(lineNum, i);
        int x = i % this->kMatrixSize;
        int y = i / this->kMatrixSize;
        this->vecData[x][y] = val;
    } */

    if(client)
    {
        for(int line_no = 0; line_no < kMatrixSize; line_no++)
        {
            for(int col_no = 0; col_no < kMatrixSize; col_no++)
            {
                this->vecData[kMatrixSize - 1 - col_no][line_no] =
                        this->client->getDetectorValue(col_no * kMatrixSize + line_no);
                //this->vecData[line_no][col_no] = this->client->getDetectorValue(col_no, kMatrixSize - 1 - line_no);
            }
        }

        //int line_no = 10;
        //int col_no = 10;
        //this->vecData[col_no][kMatrixSize - 1 - line_no] = 300 * this->client->getDetectorValue(line_no, col_no);
        //this->vecData[line_no][col_no] = 300 * this->client->getDetectorValue(col_no, kMatrixSize - 1 - line_no);
    }
}

QString RSCANMXDev3::createFilename(FrameWidget * frame)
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

QString RSCANMXDev3::qStringFromInt(int num, int numMinimumLength)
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

bool RSCANMXDev3::writeFrameDataToFile(FrameWidget *frame, QFile *file)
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

QString RSCANMXDev3::getFilePath()
{
    return QDir::currentPath() + QString("/scans/");
}


