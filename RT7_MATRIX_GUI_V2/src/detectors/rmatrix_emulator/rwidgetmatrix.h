#ifndef RWIDGETMATRIX_H
#define RWIDGETMATRIX_H

#include <QSize>
#include "rwidget.h"
#include "qcustomplot.h"

// 1) change backgroung color

namespace Ui {
class RWidgetMatrix;
}

class RWidgetMatrix : public RWidget
{
    Q_OBJECT

public:
    explicit RWidgetMatrix(QWidget *parent = nullptr,
                           QSize size = QSize(1, 1),
                           QCPRange inputRange = QCPRange(0, 1000000));
    ~RWidgetMatrix() override;

    /* virtual base functions */
    void drawData(const QVector<QVector<int>>& data) override;
    QPixmap getPixmap() override;
    void setBackgroundColor(QColor) override;

    /* non-vitrual functions */
    void setDiagramTitle(const QString& title);
private:
    QCPColorScale* colorScale = nullptr;
    QCPColorMap* colorMap = nullptr;
    QCPMarginGroup* marginGroup = nullptr;

    QCPRange displayRange{0, 100};
    QCPRange inputRange;


    Ui::RWidgetMatrix *ui;
    int xsize = 1;
    int x_min = 0;
    int x_max = x_min + xsize;

    int ysize = 1;
    int y_min = 0;
    int y_max = y_min + ysize;

    int nx = 2 * xsize - 1;
    int ny = 2 * ysize - 1;
private slots:
    void showMouseoverCellValue(QMouseEvent *event);
private:
    void initPlot();
    void setSize(QSize);
    double norm(int input);
    void applyAspectRatio();
    void resizeEvent(QResizeEvent* event) override;
};

#endif // RWIDGETMATRIX_H
