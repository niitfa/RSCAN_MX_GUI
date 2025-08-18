#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include "framewidget.h"
#include "controlbuttonstate.h"
#include "detectornames.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->widget_diagram->hide();
    setWindowTitle("RSCAN");

    QPalette palette;
    QFont font;

    /* Setup clickable label sum */
    palette.setColor(QPalette::WindowText, QColor(0, 100, 200));
    ui->label_clickableSum->setPalette(palette);
    font = ui->label_clickableSum->font();
    font.setUnderline(true);
    ui->label_clickableSum->setFont(font);

    int buttonSize = 30;

    /* Init user widgets */
    this->statusLED = new StatusLED(ui->radioButton_status, ui->label_status);
    this->statusLED->drawNoData();

    this->connectButton = new ControlButton(this, ui->pushButton_connect);
    this->connectButton->setSize(QSize(buttonSize, buttonSize));
    this->connectButton->transit(new ControlButtonConnect);

    this->launchButton = new ControlButton(this, ui->pushButton_launch);
    this->launchButton->setSize(QSize(buttonSize, buttonSize));
    this->launchButton->transit(new ControlButtonStartCapture);
    this->launchButton->hide();

    this->settingsButton = new ControlButton(this, ui->pushButton_settings);
    this->settingsButton->setSize(QSize(buttonSize, buttonSize));
    this->settingsButton->transit(new ControlButtonSettings);

    this->saveToFileButton = new ControlButton(this, ui->pushButton_save);
    this->saveToFileButton->setSize(QSize(buttonSize, buttonSize));
    this->saveToFileButton->transit(new ControlButtonSaveToFile);
    this->saveToFileButton->hide();

    this->frameList = new FrameList(ui->listWidget_frames);

    QSizePolicy policy;
    policy.setRetainSizeWhenHidden(true);
    this->launchButton->getButton()->setSizePolicy(policy);
    this->saveToFileButton->getButton()->setSizePolicy(policy);

    QObject::connect(timer, SIGNAL(timeout()), this, SLOT(update()));
}

MainWindow::~MainWindow()
{
    delete timer;
    delete statusLED;
    delete launchButton;
    delete connectButton;
    delete settingsButton;
    delete frameList;
    delete settingsWindow;
    delete rdevice;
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

ControlButton* MainWindow::getSaveToFileButton()
{
    return this->saveToFileButton;
}

SettingsWindow* MainWindow::getSettingsWindow()
{
    return this->settingsWindow;
}

RDevice* MainWindow::getDevice()
{
    return this->rdevice;
}

FrameList* MainWindow::getFrameList()
{
    return this->frameList;
}

QStatusBar *MainWindow::getStatusBar()
{
    return ui->statusBar;
}

void MainWindow::setDevice(RDevice* rd)
{
    if(this->timer)
    {
        this->timer->stop();
    }

    if(this->rdevice)
    {
        ui->listWidget_frames->clear();
        this->removeOldRWidget();
        delete this->rdevice;
    }

    if(rd)
    {
        this->rdevice = rd;
        this->rdevice->setExternalFrameList(this->frameList);
        this->addNewRWidget();
        this->rdevice->drawFrame(0);
        this->restartTimer();
    }
}

void MainWindow::update()
{
    if(this->rdevice)
    {
        this->rdevice->update();
    }
}

void MainWindow::on_label_clickableSum_clicked()
{
    // bold text
    QFont font = ui->label_clickableSum->font();
    font.setWeight(QFont::Weight::Light);
    ui->label_clickableSum->setFont(font);

    if(this->rdevice)
    {
        FrameList* f = this->rdevice->getExternalFrameList();
        if(f)
        {
            f->addSum();
            int lastElementIndex = ui->listWidget_frames->count() - 1;
            this->rdevice->drawFrame(lastElementIndex);
            f->getFrame(lastElementIndex)->setPixmap(
                        this->rdevice->getWidget()->getPixmap()
                        );
        }
    }
}

void MainWindow::on_label_clickableSum_released()
{
    // unbold text
    QFont font = ui->label_clickableSum->font();
    font.setWeight(QFont::Weight::Normal);
    ui->label_clickableSum->setFont(font);

}

void MainWindow::on_listWidget_frames_itemClicked(QListWidgetItem *item)
{
    int index = ui->listWidget_frames->row(item);
    if(this->rdevice)
    {
        this->rdevice->drawFrame(index);
    }
    ui->statusBar->clearMessage();
}

void MainWindow::on_pushButton_connect_clicked()
{
    if(this->connectButton)
    {
        this->connectButton->clicked();
    }
    ui->statusBar->clearMessage();
}

void MainWindow::on_pushButton_launch_clicked()
{
    if(this->launchButton)
    {
        this->launchButton->clicked();
    }
    ui->statusBar->clearMessage();
}

void MainWindow::on_pushButton_settings_clicked()
{
    if(this->settingsButton)
    {
        this->settingsButton->clicked();
    }
}

void MainWindow::on_pushButton_save_clicked()
{
    if(this->saveToFileButton)
    {
        this->saveToFileButton->clicked();
    }
}

// private
void MainWindow::closeEvent(QCloseEvent *event)
{
    QMainWindow::closeEvent(event);

    /* Safe disconnect */
    if(this->rdevice)
    {
        this->rdevice->disconnect();
    }
}

void MainWindow::restartTimer()
{
    if(this->timer)
    {
        timer->setSingleShot(false);
        timer->setInterval(rdevice->getUpdatePeriod());
        timer->start();
    }
}

void MainWindow::removeOldRWidget()
{
    if(this->rdevice->getWidget())
    {
        ui->horizontalLayoutDiagram->removeWidget(this->rdevice->getWidget());
    }
}

void MainWindow::addNewRWidget()
{
    if(this->rdevice->getWidget())
    {
        this->rdevice->getWidget()->setBackgroundColor(palette().color(QPalette::Background));
        ui->horizontalLayoutDiagram->addWidget(this->rdevice->getWidget());
    }
}
