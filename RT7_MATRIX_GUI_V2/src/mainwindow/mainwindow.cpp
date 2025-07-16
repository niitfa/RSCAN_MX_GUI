#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QPainter>
#include "controlbuttonstate.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /* Init user widgets */
    this->statusLED = new StatusLED(ui->radioButton_status, ui->label_status);
    this->statusLED->drawNoData();

    this->controlButton = new ControlButton(this, ui->pushButton_control);
    this->controlButton->transit(new ControlButtonConnect);


    for(int i = 0; i < 30; i++)
    {
        QListWidgetItem* item = new QListWidgetItem();
        item->setSizeHint(QSize(item->sizeHint().width(), 60));
        item->setText("item " + QString::fromStdString(std::to_string(i)));

        QIcon icon;
        icon.paint(new QPainter(), QRect());
        item->setIcon(icon);
        item->setWhatsThis("item " + QString::fromStdString(std::to_string(i)));
        ui->listWidget_frames->addItem(item);
    }

}

MainWindow::~MainWindow()
{
    delete statusLED;
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    ui->listWidget_frames->clear();
    ui->lineEdit->clear();
}

void MainWindow::on_listWidget_frames_itemClicked(QListWidgetItem *item)
{
       ui->lineEdit->setText(item->text());
}


void MainWindow::on_pushButton_control_clicked()
{
    if(this->controlButton)
    {
        this->controlButton->clicked();
    }
}
