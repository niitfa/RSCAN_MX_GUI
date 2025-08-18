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
    setMinimumSize(600, 500);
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
    double raw_x = ui->plot->xAxis->pixelToCoord(event->pos().x());
    double raw_y = ui->plot->yAxis->pixelToCoord(event->pos().y());
    int x = static_cast<int>(round(raw_x));
    int y = static_cast<int>(round(raw_y));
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
    connect(ui->plot, SIGNAL(mouseMove(QMouseEvent*)), this , SLOT(showMouseoverCellValue(QMouseEvent*)));

    this->nx = 2 * this->xsize - 1;
    this->ny = 2 * this->ysize - 1;

    ui->plot->sizePolicy().setHeightForWidth(true);
    ui->plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->plot->axisRect()->setupFullAxesBox(true);
    ui->plot->xAxis->setLabel("x");
    ui->plot->yAxis->setLabel("y");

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
    this->x_max = this->xsize - 1;
    this->x_min = 0;
    this->y_max = this->ysize - 1;
    this->y_min = 0;

}

double RWidgetMatrix::norm(int input)
{
    double b = this->displayRange.lower;
    double k = (this->displayRange.upper - this->displayRange.lower)
            / (this->inputRange.upper - this->inputRange.lower);
    return (k * input + b);
}

void RWidgetMatrix::applyAspectRatio()
{
    double m_ratio = 1; // square
    int w = ui->plot->width();
    int h = ui->plot->height();
    double aspect = static_cast<double>(h)/static_cast<double>(w);
    if(aspect < m_ratio) // parent is too wide
    {
        //int target_width = static_cast<int>(static_cast<double>(h)/m_ratio);
        ////ui->plot->setGeometry(ui->plot->x(), ui->plot->y(), target_width, h);
        //ui->plot->axisRect()->setMaximumSize(target_width, h);
        ////ui->plot->setMaximumWidth(target_width);
        ////ui->plot->setMaximumHeight(h);

        int target_width = static_cast<int>(static_cast<double>(h + colorScale->rect().width()) / m_ratio);
        ui->plot->setMaximumWidth(target_width);
       // ui->plot->setMinimumHeight(h);
    }
    else // parent is too high
    {
        //int target_heigth = static_cast<int>(static_cast<double>(w)*m_ratio);
        ////ui->plot->setGeometry(ui->plot->x(), ui->plot->y(), w, target_heigth);
        //ui->plot->axisRect()->setMaximumSize(w, target_heigth);
        //// ui->plot->setMaximumHeight(target_heigth);
        //// ui->plot->setMaximumWidth(w);
        ///
        int target_heigth = static_cast<int>(static_cast<double>(w - colorScale->rect().width()) * m_ratio);
        //ui->plot->setMinimumWidth(w);
        ui->plot->setMaximumHeight(target_heigth);
    }
    std::cout << "w: " << ui->plot->width() << "\th: " << ui->plot->height() << std::endl;
}

void RWidgetMatrix::resizeEvent(QResizeEvent *event)
{
    RWidget::resizeEvent(event);
    //this->applyAspectRatio();
}


