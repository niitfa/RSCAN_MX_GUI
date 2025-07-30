#ifndef RWIDGET_H
#define RWIDGET_H

#include <QWidget>
#include <QPixmap>

namespace Ui {
class RWidget;
}

class RWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RWidget(QWidget *parent = nullptr);
    ~RWidget() override;

    /* as pure virtual */
    virtual void drawData(const QVector<QVector<int>> & data) = 0;
    virtual QPixmap getPixmap() = 0;
    virtual void setBackgroundColor(QColor);

private:
    Ui::RWidget *ui;
};

#endif // RWIDGET_H
