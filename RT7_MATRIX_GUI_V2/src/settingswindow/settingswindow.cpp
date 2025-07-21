#include "settingswindow.h"
#include "ui_settingswindow.h"

SettingsWindow::SettingsWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsWindow)
{
    ui->setupUi(this);
    setWindowTitle("Настройки");
    setFixedSize(500, 650);

    this->networkWidget = new NetworkSettings(this);
    this->detectorTypeWidget = new DetectorType(this);
    //this->savingWidget = new SavingSettings(this);

    /* add network widget */
    if(this->networkWidget)
    {
        this->addCustomWidget(this->networkWidget);
    }

    if(this->detectorTypeWidget)
    {
        this->addCustomWidget(this->detectorTypeWidget);
    }

    if(this->savingWidget)
    {
        this->addCustomWidget(this->savingWidget);
    }
}

SettingsWindow::~SettingsWindow()
{
    delete detectorTypeWidget;
    delete networkWidget;
    delete savingWidget;
    delete ui;
}

void SettingsWindow::addCustomWidget(QWidget* widget)
{
    QListWidgetItem* newItem = new QListWidgetItem();
    newItem->setFlags(newItem->flags() & ~Qt::ItemIsEnabled);
    newItem->setSizeHint(widget->sizeHint());
    ui->listWidget_settings->addItem(newItem);
    ui->listWidget_settings->setItemWidget(newItem, widget);
}

void SettingsWindow::on_pushButton_exit_clicked()
{
    this->close();
}
