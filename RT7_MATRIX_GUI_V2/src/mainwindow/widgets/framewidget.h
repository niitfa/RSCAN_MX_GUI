#ifndef FRAMEWIDGET_H
#define FRAMEWIDGET_H

#include <QWidget>
#include <QIcon>
#include <QTime>
#include <QColor>
#include <QPixmap>
#include <QString>
#include <QVector>
#include <QDate>
#include <QTime>

namespace Ui {
class FrameWidget;
}

class FrameWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FrameWidget(QWidget *parent = nullptr);
    ~FrameWidget();

    void setPixmap(const QPixmap& pixmap);
    void setTime(const QTime& time);
    void setTitle (const QString& title);
    void setData(const QVector<QVector<int>>& data);

    const QVector<QVector<int>>& getData() const;
    QString getTitle();
    QString getTimeString();
    QTime* getTime();
    QDate* getDate();
private:
    Ui::FrameWidget *ui;

    QVector<QVector<int>> data;

    QPixmap* pixmap = nullptr;
    QTime* time = nullptr;
    QDate date = QDate::currentDate();
    int num = 0;

    QString title;
    QColor numTextColor{0, 0, 0};
    QColor timeTextColor{100, 100, 100};

private:
};

#endif // FRAMEWIDGET_H
