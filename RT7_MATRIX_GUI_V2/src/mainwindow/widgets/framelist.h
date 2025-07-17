#ifndef FRAMELIST_H
#define FRAMELIST_H

#include "framewidget.h"
#include <QListWidget>
#include <QVector>
#include <QPixmap>
#include <QString>

class FrameList
{
public:
    FrameList(QListWidget* listWidget);
    ~FrameList();

    void addFrame(const QPixmap& pixmap);
    void clearAll();

private:
    QListWidget* listWidget = nullptr;
    QVector<FrameWidget*> vecFrames;
    QVector<QListWidgetItem*> vecItems;
};

#endif // FRAMELIST_H
