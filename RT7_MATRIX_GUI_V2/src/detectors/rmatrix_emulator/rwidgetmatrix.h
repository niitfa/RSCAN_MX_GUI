#ifndef RWIDGETMATRIX_H
#define RWIDGETMATRIX_H

#include "rwidget.h"
#include "qcustomplot.h"

namespace Ui {
class RWidgetMatrix;
}

class RWidgetMatrix : public RWidget
{
    Q_OBJECT

public:
    explicit RWidgetMatrix(QWidget *parent = nullptr);
    ~RWidgetMatrix() override;
    void setSize(int x, int y);

    /* virtual base functions */
    void drawData(const QVector<QVector<int>>& data) override;

private:
    Ui::RWidgetMatrix *ui;
    int xsize = 1;
    int ysize = 1;
private:
    void initPlot();
    void resizeEvent(QResizeEvent *) override;
};

#endif // RWIDGETMATRIX_H
