#include "networksettings.h"
#include "ui_networksettings.h"
#include <QFont>
#include <QSize>
#include <iostream>
#include "settings.h"

NetworkSettings::NetworkSettings(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::NetworkSettings)
{
    ui->setupUi(this);
    this->underlineTitle();
    this->setLineEditSizes(QSize(45, 25), QSize(70, 25));
    this->showAll();
}

NetworkSettings::~NetworkSettings()
{
    delete ui;
}

void NetworkSettings::applySettings()
{
    QString ip =
            ui->lineEdit_IP0->text() + '.' +
            ui->lineEdit_IP1->text() + '.' +
            ui->lineEdit_IP2->text() + '.' +
            ui->lineEdit_IP3->text();
    Settings::set(Settings::Key::IP, Settings::Section::Detector) = ip;
    Settings::set(Settings::Key::InputPort, Settings::Section::Detector) =
            ui->lineEdit_inputPort->text();
    Settings::set(Settings::Key::OutputPort, Settings::Section::Detector) =
            ui->lineEdit_outputPort->text();
}

void NetworkSettings::show()
{
    QWidget::show();
    this->showAll();
}

void NetworkSettings::underlineTitle()
{
    ui->label_title->font();
    QFont font = ui->label_title->font();
    font.setUnderline(true);
    font.setWeight(QFont::Weight::Normal);
    ui->label_title->setFont(font);
}

void NetworkSettings::setLineEditSizes(QSize ipLineSize, QSize portLineSize)
{
   ui->lineEdit_IP0->setFixedSize(ipLineSize);
   ui->lineEdit_IP1->setFixedSize(ipLineSize);
   ui->lineEdit_IP2->setFixedSize(ipLineSize);
   ui->lineEdit_IP3->setFixedSize(ipLineSize);

   ui->lineEdit_inputPort->setFixedSize(portLineSize);
   ui->lineEdit_outputPort->setFixedSize(portLineSize);
}

void NetworkSettings::showIP(const QString& ip)
{
    QStringList listIP = ip.split('.');
    ui->lineEdit_IP0->setText(listIP.at(0));
    ui->lineEdit_IP1->setText(listIP.at(1));
    ui->lineEdit_IP2->setText(listIP.at(2));
    ui->lineEdit_IP3->setText(listIP.at(3));
}

void NetworkSettings::showInputPort(const uint16_t& inputPort)
{
    ui->lineEdit_inputPort->setText(QString::number(inputPort));
}

void NetworkSettings::showOutputPort(const uint16_t& outputPort)
{
    ui->lineEdit_outputPort->setText(QString::number(outputPort));
}

void NetworkSettings::showAll()
{
    showIP(Settings::get(Settings::Key::IP, Settings::Section::Detector).toString());
    showInputPort(Settings::get(Settings::Key::InputPort, Settings::Section::Detector).toInt());
    showOutputPort(Settings::get(Settings::Key::OutputPort, Settings::Section::Detector).toInt());
}

void NetworkSettings::on_lineEdit_IP0_editingFinished()
{
    QString validated = this->validateIPByte(
                ui->lineEdit_IP0->text()
                );
    ui->lineEdit_IP0->setText(validated);
}

void NetworkSettings::on_lineEdit_IP1_editingFinished()
{
    QString validated = this->validateIPByte(
                ui->lineEdit_IP1->text()
                );
    ui->lineEdit_IP1->setText(validated);

}

void NetworkSettings::on_lineEdit_IP2_editingFinished()
{
    QString validated = this->validateIPByte(
                ui->lineEdit_IP2->text()
                );
    ui->lineEdit_IP2->setText(validated);
}

void NetworkSettings::on_lineEdit_IP3_editingFinished()
{
    QString validated = this->validateIPByte(
                ui->lineEdit_IP3->text()
                );
    ui->lineEdit_IP3->setText(validated);
}

void NetworkSettings::on_lineEdit_inputPort_editingFinished()
{
    QString validated = this->validatePort(
                ui->lineEdit_inputPort->text()
                );
    ui->lineEdit_inputPort->setText(validated);
}

void NetworkSettings::on_lineEdit_outputPort_editingFinished()
{
    QString validated = this->validatePort(
                ui->lineEdit_outputPort->text()
                );
    ui->lineEdit_outputPort->setText(validated);
}

QString NetworkSettings::validateIPByte(const QString& strByteIP)
{
    const int uint8_max = 255;
    try {
        int resInt = std::stoi(strByteIP.toStdString());
        if(resInt < 0 || resInt > uint8_max)
        {
            return QString::number(0);
        }
        else
        {
            return QString::number(resInt);
        }
    } catch (...)
    {
        return QString::number(0);
    }
}

QString NetworkSettings::validatePort(const QString& strPort)
{
    const int uint16_max = 65535;
    try {
        int resInt = strPort.toInt();
        if(resInt < 0 || resInt > uint16_max)
        {
            return QString::number(0);
        }
        else
        {
            return QString::number(resInt);
        }
    } catch (...)
    {
        return QString::number(0);
    }
}

