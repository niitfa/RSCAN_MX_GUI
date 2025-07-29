#include "framelist.h"
#include <iostream>

FrameList::FrameList(QListWidget* listWidget) : listWidget { listWidget }
{    
    if(listWidget)
    {
        listWidget->setStyleSheet("QListView::item:selected{"
                   "background-color: rgb(230, 245, 245);"
                   "}");
    }

    this->enableStream(false);
}

FrameList::~FrameList()
{
    this->clearAll();
}

void FrameList::addFrame(const QPixmap& pixmap, const QVector<QVector<int>>& data)
{
    QString title = QString("Снимок №" + QString::number(this->vecFrames.size()));
    this->addNamedFrame(pixmap, title, data);
}

void FrameList::addSum()
{
    if(!this->sumFrame && !this->vecFrames.empty())
    {
        this->sumFrame = new FrameWidget();

        QVector<QVector<int>> sumData;
        this->getDataSum(sumData);

        this->sumFrame->setTitle("Сумма снимков");
        this->sumFrame->setTime(QTime::currentTime());
        this->sumFrame->setPixmap(QPixmap());
        this->sumFrame->setData(sumData);

        QListWidgetItem* sumItem = new QListWidgetItem();
        sumItem->setSizeHint(this->sumFrame->sizeHint());
        this->listWidget->addItem(sumItem);
        this->listWidget->setItemWidget(sumItem, this->sumFrame);

        this->vecFrames.push_back(sumFrame);
        this->vecItems.push_back(sumItem);
    }
}

void FrameList::clearAll()
{
    if(this->listWidget)
    {
        this->listWidget->clear();
    }

    this->vecFrames.clear();
    this->vecItems.clear();
    this->addStreamWidget();
    this->sumFrame = nullptr;
}

void FrameList::changeStreamFrame(const QPixmap &newPixmap, const QString &newName)
{
    if(this->withStream && this->liveFrame)
    {
        this->liveFrame->setTime(QTime::currentTime());
        this->liveFrame->setPixmap(newPixmap);
    }
}

void FrameList::enableStream(bool enabled)
{
    this->withStream = enabled;
    this->clearAll();
}

FrameWidget *FrameList::getFrame(int index)
{
    QListWidgetItem* item = this->listWidget->item(index);
    return static_cast<FrameWidget*>(this->listWidget->itemWidget(item));
}

bool FrameList::checkStreamable(FrameWidget* frameWidget)
{
    if(frameWidget)
    {
        return (frameWidget == this->liveFrame);
    }
    return false;
}


void FrameList::addNamedFrame(const QPixmap &pixmap,
                              const QString& name,
                              const QVector<QVector<int>>& data
        )
{
    FrameWidget* newFrame = new FrameWidget;
    newFrame->setTitle(name);
    newFrame->setTime(QTime::currentTime());
    newFrame->setPixmap(pixmap);
    newFrame->setData(data);

    QListWidgetItem* newItem = new QListWidgetItem();
    newItem->setSizeHint(newFrame->sizeHint());
    this->listWidget->addItem(newItem);
    this->listWidget->setItemWidget(newItem, newFrame);
    this->vecFrames.push_back(newFrame);
    this->vecItems.push_back(newItem);
}

void FrameList::addStreamWidget()
{
    if(withStream)
    {
        this->liveFrame = new FrameWidget();
        this->liveFrame->setTitle("Трансляция");
        this->liveFrame->setTime(QTime::currentTime());
        this->liveFrame->setPixmap(QPixmap());

        QListWidgetItem* streamItem = new QListWidgetItem();
        streamItem->setSizeHint(this->liveFrame->sizeHint());
        this->listWidget->addItem(streamItem);
        this->listWidget->setItemWidget(streamItem, this->liveFrame);
    }
}

void FrameList::getDataSum(QVector<QVector<int> > &data)
{
    // clear vector
    for(auto str : data)
    {
        str.clear();
    }
    data.clear();

    // fill vector with zeros


    // calculate [i,j] values
    if(!this->vecFrames.empty())
    {
        const QVector<QVector<int>> & dataInstance = this->vecFrames[0]->getData();
        int i_max = dataInstance.size();
        int j_max = 0;
        if(i_max > 0)
        {
            j_max = dataInstance[0].size();
        }

        for(int i = 0; i < i_max; i++)
        {
            for (int j = 0; j < j_max; j++)
            {

            }
        }

    }
}
