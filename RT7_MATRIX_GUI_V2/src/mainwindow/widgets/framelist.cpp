#include "framelist.h"

FrameList::FrameList(QListWidget* listWidget) : listWidget { listWidget }
{
    if(listWidget)
    {
        listWidget->setStyleSheet("QListView::item:selected{"
                   "background-color: rgb(230, 245, 245);"
                   "}");
    }

}

FrameList::~FrameList()
{
    this->clearAll();
}

void FrameList::addFrame(const QPixmap& pixmap)
{
    FrameWidget* newFrame = new FrameWidget;

    newFrame->setNumber(this->vecFrames.size());
    newFrame->setTime(QTime::currentTime());
    newFrame->setPixmap(pixmap);

    QListWidgetItem* newItem = new QListWidgetItem();
    newItem->setSizeHint(newFrame->sizeHint());
    this->listWidget->addItem(newItem);
    this->listWidget->setItemWidget(newItem, newFrame);
    this->vecFrames.push_back(newFrame);
    this->vecItems.push_back(newItem);
}

void FrameList::clearAll()
{
    // clear list
    if(this->listWidget)
    {
        this->listWidget->clear();
    }

    this->vecFrames.clear();
    this->vecItems.clear();
}
