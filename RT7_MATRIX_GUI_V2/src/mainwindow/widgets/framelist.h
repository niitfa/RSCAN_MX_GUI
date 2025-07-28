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
    void changeStreamFrame(const QPixmap& newPixmap, const QString& newName = "");
    void enableStream(bool enabled = true);

private:
    FrameWidget* liveFrame = new FrameWidget();
    QListWidget* listWidget = nullptr;
    QVector<FrameWidget*> vecFrames;
    QVector<QListWidgetItem*> vecItems;
    bool withStream = false;
private:
    void addNamedFrame(const QPixmap& pixmap, const QString& name);
    void addStreamWidget();
};

#endif // FRAMELIST_H
