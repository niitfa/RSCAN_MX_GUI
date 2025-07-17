#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QPainter>
#include "framewidget.h"
#include "controlbuttonstate.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /* Init user widgets */
    this->statusLED = new StatusLED(ui->radioButton_status, ui->label_status);
    this->statusLED->drawNoData();

    this->connectButton = new ControlButton(this, ui->pushButton_connect);
    this->connectButton->transit(new ControlButtonConnect);

    this->launchButton = new ControlButton(this, ui->pushButton_launch);
    this->launchButton->transit(new ControlButtonStartCapture);
    this->launchButton->hide();

    this->frameList = new FrameList(ui->listWidget_frames);

}

MainWindow::~MainWindow()
{
    delete statusLED;
    delete launchButton;
    delete connectButton;
    delete frameList;
    delete ui;
}

StatusLED* MainWindow::getStatusLED()
{
    return this->statusLED;
}

ControlButton* MainWindow::getConnectButton()
{
    return this->connectButton;
}

ControlButton* MainWindow::getLaunchButton()
{
    return this->launchButton;
}

void MainWindow::on_listWidget_frames_itemClicked(QListWidgetItem *item)
{
       ui->lineEdit->setText(item->text());
}


void MainWindow::on_pushButton_connect_clicked()
{
    if(this->connectButton)
    {
        this->connectButton->clicked();
    }
}

void MainWindow::on_pushButton_launch_clicked()
{
    if(this->launchButton)
    {
        this->launchButton->clicked();
    }
}

void MainWindow::on_pushButton_clear_clicked()
{
    this->frameList->clearAll();
}

void MainWindow::on_pushButton_add_clicked()
{
     this->frameList->addFrame(QPixmap(":/img/test_icon.png"));
}
