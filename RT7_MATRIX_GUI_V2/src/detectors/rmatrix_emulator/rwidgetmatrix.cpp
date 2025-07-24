#include "rwidgetmatrix.h"
#include "ui_rwidgetmatrix.h"
#include <QtMath>

#include <iostream>

RWidgetMatrix::RWidgetMatrix(QWidget *parent) :
    RWidget(parent),
    ui(new Ui::RWidgetMatrix)
{
    ui->setupUi(this);
    initPlot();
}

RWidgetMatrix::~RWidgetMatrix()
{
    delete ui;
}

void RWidgetMatrix::setSize(int x, int y)
{
    this->xsize = x;
    this->ysize = y;
}

void RWidgetMatrix::drawData(const QVector<QVector<int>>& data)
{
    Q_UNUSED(data);
}

// private
void RWidgetMatrix::initPlot()
{

    // поменять цвет фона (опционально)
    // значение под курсором
    // забазироваться на ф-цию drawData()
    // даблклик по шкале - сброс в дефолный рэндж


    //QPalette palette;
    //palette.setColor(QPalette::ColorRole::Foreground, QColor(220, 220, 220));
    //ui->plot->setPalette(palette);

    ui->plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

    ui->plot->axisRect()->setupFullAxesBox(true);
    ui->plot->xAxis->setLabel("x");
    ui->plot->yAxis->setLabel("y");

    // set up the QCPColorMap
    QCPColorMap* colorMap = new QCPColorMap(ui->plot->xAxis, ui->plot->yAxis);
    //this->colorMap->data()->setSize(this->xsize, this->ysize);
    int nx = 200;
    int ny = 200;
    colorMap->data()->setSize(nx, ny);
    colorMap->data()->setRange(
                //QCPRange(-(this->xsize - 1)/2, + (this->xsize - 1)/2),
                //QCPRange(-(this->ysize - 1)/2, + (this->ysize - 1)/2)
                QCPRange(-4, +4),
                QCPRange(-4, +4)
                );

    double x, y, z;
    //for(int ix = 0; ix < this->xsize; ix++)
    for(int ix = 0; ix < nx; ix++)
    {
        //for(int iy = 0; iy < this->ysize; iy++)
        for(int iy = 0; iy < ny; iy++)
        {
            colorMap->data()->cellToCoord(ix, iy, &x, &y);
            double r = 3 * qSqrt(x*x + y*y) + 1e-2;
            z = 2*x*(qCos(r + 2)/r - qSin(r + 2)/r);
            //std::cout << "z = " << z << std::endl;
            colorMap->data()->setCell(ix, iy, z);
        }
    }

    // add a color scale
    QCPColorScale* colorScale = new QCPColorScale(ui->plot);
    ui->plot->plotLayout()->addElement(0, 1, colorScale);
    colorScale->setType(QCPAxis::atRight);
    colorMap->setColorScale(colorScale);
    colorScale->axis()->setLabel("Dose rate");

    // set the color gradient of the color map to one of the presets:
    colorMap->setGradient(QCPColorGradient::gpThermal); // gpPolar
    colorMap->rescaleDataRange();

    QCPMarginGroup* marginGroup = new QCPMarginGroup(ui->plot);
    ui->plot->axisRect()->setMarginGroup(QCP::msBottom|QCP::msTop,  marginGroup);
    colorScale->setMarginGroup(QCP::msBottom|QCP::msTop,  marginGroup);

    // rescale the key (x) and value (y) axes so the whole color map is visible:
    //this->plot->xAxis->set

   // connect(colorScale, mouseDoubleClickEvent(), colorScale, SLOT(setRa))
    colorScale->setRangeDrag(true);
    colorScale->setRangeZoom(true);
    ui->plot->axisRect()->setRangeZoom(Q_NULLPTR); // disable zooming
    ui->plot->axisRect()->setRangeDrag(Q_NULLPTR); // disable dragging


    ui->plot->rescaleAxes();
}

void RWidgetMatrix::resizeEvent(QResizeEvent *event)
{
    RWidget::resizeEvent(event);
    if(ui->plot)
    {
        // resize
        ui->plot->setGeometry(ui->plot->geometry());
    }
}


