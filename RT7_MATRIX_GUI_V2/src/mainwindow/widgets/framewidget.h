#ifndef FRAMEWIDGET_H
#define FRAMEWIDGET_H

#include <QWidget>
#include <QIcon>
#include <QTime>
#include <QColor>
#include <QPixmap>
#include <QString>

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

private:
    Ui::FrameWidget *ui;

    QPixmap* pixmap = nullptr;
    QTime* time = nullptr;
    int num = 0;

    QColor numTextColor{0, 0, 0};
    QColor timeTextColor{100, 100, 100};

private:
    QString getTimeString();
};

#endif // FRAMEWIDGET_H
