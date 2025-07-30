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

    void addFrame(const QPixmap& pixmap, const QVector<QVector<int>>& data = QVector<QVector<int>>());
    void addSum();
    void clearAll();
    void changeStreamFrame(const QPixmap& newPixmap, const QString& newName = "");
    void enableStream(bool enabled = true);
    FrameWidget* getFrame(int index);
    bool checkStreamable(FrameWidget*);


private:
    FrameWidget* liveFrame = new FrameWidget();
    FrameWidget* sumFrame = nullptr;

    QListWidget* listWidget = nullptr;
    QVector<FrameWidget*> vecFrames;
    QVector<QListWidgetItem*> vecItems;
    bool withStream = false;
private:
    void addNamedFrame(const QPixmap& pixmap,
                       const QString& name,
                       const QVector<QVector<int>>& data = QVector<QVector<int>>());
    void addStreamWidget();
    QVector<QVector<int>> getDataSum();
    int getAverageValue(int str, int col);
};

#endif // FRAMELIST_H
