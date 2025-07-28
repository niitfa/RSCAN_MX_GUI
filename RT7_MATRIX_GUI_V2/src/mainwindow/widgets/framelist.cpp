#include "framelist.h"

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

void FrameList::addFrame(const QPixmap& pixmap)
{
    QString title = QString("Снимок №" + QString::number(this->vecFrames.size()));
    this->addNamedFrame(pixmap, title);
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

void FrameList::addNamedFrame(const QPixmap &pixmap, const QString& name)
{
    FrameWidget* newFrame = new FrameWidget;
    newFrame->setTitle(name);
    newFrame->setTime(QTime::currentTime());
    newFrame->setPixmap(pixmap);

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
