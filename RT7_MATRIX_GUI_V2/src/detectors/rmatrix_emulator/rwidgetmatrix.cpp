#include "rwidgetmatrix.h"
#include "ui_rwidgetmatrix.h"
#include <QtMath>

#include <iostream>

RWidgetMatrix::RWidgetMatrix(QWidget *parent, QSize size, QCPRange inputRange) :
    RWidget(parent),
    inputRange { inputRange },
    ui(new Ui::RWidgetMatrix)
{
    ui->setupUi(this);
    this->setSize(size);
    this->initPlot();
}


RWidgetMatrix::~RWidgetMatrix()
{
    delete ui;
}

void RWidgetMatrix::drawData(const QVector<QVector<int>>& data)
{
    int x_max = qMin(data.size(), this->xsize);
    int y_max = 0;

    if(x_max > 0)
    {
        y_max = qMin(data[0].size(), this->ysize);
    }

    if(x_max > 0 && y_max > 0)
    {
        colorMap->data()->setCell(0, 0, norm(data[0][0])); // bot left
    }

    for(int ix = 0; ix < x_max - 1; ix++)
    {
        colorMap->data()->setCell(2*ix + 1, 0, norm(data[ix][0]) / 2 + norm(data[ix + 1][0]) / 2); // bot mid
        colorMap->data()->setCell(2*ix + 2, 0, norm(data[ix + 1][0])); // bot right
        for(int iy = 0; iy < y_max - 1; iy++)
        {
            if(this->colorMap)
            {
                colorMap->data()->setCell(2*ix, 2*iy + 2, norm(data[ix][iy + 1])); // top left
                colorMap->data()->setCell(2*ix + 1, 2*iy + 2, norm(data[ix][iy + 1]) / 2 + norm(data[ix + 1][iy + 1]) / 2); // top mid
                colorMap->data()->setCell(2*ix + 2, 2*iy + 2, norm(data[ix + 1][iy + 1])); // top right
                colorMap->data()->setCell(2*ix, 2*iy + 1, norm(data[ix][iy]) / 2 + norm(data[ix][iy + 1]) / 2); // mid left
                colorMap->data()->setCell(2*ix + 1, 2*iy + 1, norm(data[ix][iy]) / 4 + norm(data[ix][iy + 1]) / 4 +
                       norm(data[ix + 1][iy]) / 4 + norm(data[ix + 1][iy + 1]) / 4); // mid mid
                colorMap->data()->setCell(2*ix + 2, 2*iy + 1, norm(data[ix + 1][iy]) / 2 + norm(data[ix + 1][iy + 1]) / 2); // mid right
            }
        }
    }
    ui->plot->replot();
}

QPixmap RWidgetMatrix::getPixmap()
{
    QPoint topLeft = ui->plot->axisRect()->topLeft();
    QSize size = ui->plot->axisRect()->size();
    QRect selection = QRect(topLeft, size);
    return ui->plot->toPixmap().copy(selection);
}

void RWidgetMatrix::setBackgroundColor(QColor color)
{
    ui->plot->setBackground(QBrush(color));
}

void RWidgetMatrix::setDiagramTitle(const QString &title)
{
    ui->label_frame->setText(title);
}

void RWidgetMatrix::showMouseoverCellValue(QMouseEvent *event)
{
    int x = ui->plot->xAxis->pixelToCoord(event->pos().x());
    int y = ui->plot->yAxis->pixelToCoord(event->pos().y());
    if(x >= this->x_min && x <= this->x_max && y >= this->y_min && y <= this->y_max)
    {
        int x_cell, y_cell;
        this->colorMap->data()->coordToCell(x, y, &x_cell, &y_cell);
        double val = this->colorMap->data()->cell(x_cell, y_cell);
        setToolTip(QString("(%1, %2)\n%3").arg(x).arg(y).arg(val));
    }
}

// private
void RWidgetMatrix::initPlot()
{

    // поменять цвет фона (опционально)
    // даблклик по шкале - сброс в дефолный рендж
    // диапазон шкалы от 0 до 100 по дефолту, кнопка автовыбора ренджа
    //ui->plot->setBackground(QBrush(QColor("#b3daff")));

    connect(ui->plot, SIGNAL(mouseMove(QMouseEvent*)), this , SLOT(showMouseoverCellValue(QMouseEvent*)));

    this->nx = 2 * this->xsize - 1;
    this->ny = 2 * this->ysize - 1;

    ui->plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->plot->axisRect()->setupFullAxesBox(true);
    ui->plot->xAxis->setLabel("x");
    ui->plot->yAxis->setLabel("y");

    // background (???)

    // set up the QCPColorMap
    this->colorMap = new QCPColorMap(ui->plot->xAxis, ui->plot->yAxis);
    colorMap->data()->setSize(this->nx, this->ny);
    colorMap->data()->setRange(
                QCPRange(this->x_min, this->x_max),
                QCPRange(this->y_min, this->y_max)
                );

    // add a color scale
    this->colorScale = new QCPColorScale(ui->plot);
    ui->plot->plotLayout()->addElement(0, 1, colorScale);
    colorScale->setType(QCPAxis::atRight);
    colorMap->setColorScale(colorScale);
    colorScale->axis()->setLabel("Dose rate");
    colorScale->axis()->setRange(this->displayRange);

    // set the color gradient of the color map to one of the presets:
    colorMap->setGradient(QCPColorGradient::gpThermal); // gpPolar
    colorMap->rescaleDataRange();

    this->marginGroup = new QCPMarginGroup(ui->plot);
    ui->plot->axisRect()->setMarginGroup(QCP::msBottom|QCP::msTop,  marginGroup);
    colorScale->setMarginGroup(QCP::msBottom|QCP::msTop,  marginGroup);

    // rescale the key (x) and value (y) axes so the whole color map is visible:
    colorScale->setRangeDrag(true);
    colorScale->setRangeZoom(true);
    ui->plot->axisRect()->setRangeZoom(Q_NULLPTR); // disable zooming
    ui->plot->axisRect()->setRangeDrag(Q_NULLPTR); // disable dragging
    ui->plot->rescaleAxes();
}

void RWidgetMatrix::setSize(QSize size)
{
    this->xsize = size.width();
    this->ysize = size.height();
    this->nx = 2 * this->xsize - 1;
    this->ny = 2 * this->ysize - 1;
    this->x_max = (this->xsize - 1)/2;
    this->x_min = -(this->xsize - 1)/2;
    this->y_max = (this->ysize - 1)/2;
    this->y_min = -(this->ysize - 1)/2;
}

double RWidgetMatrix::norm(int input)
{
    double b = this->displayRange.lower;
    double k = (this->displayRange.upper - this->displayRange.lower)
            / (this->inputRange.upper - this->inputRange.lower);
    return (k * input + b);
}


