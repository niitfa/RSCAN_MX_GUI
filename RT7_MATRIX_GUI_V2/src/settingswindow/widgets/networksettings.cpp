#include "networksettings.h"
#include "ui_networksettings.h"
#include <QFont>
#include <QSize>

NetworkSettings::NetworkSettings(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::NetworkSettings)
{
    ui->setupUi(this);

    /* underline widget title */
    ui->label_title->font();
    QFont font = ui->label_title->font();
    font.setUnderline(true);
    font.setWeight(QFont::Weight::Normal);
    ui->label_title->setFont(font);

    /* set lineEdit sizes */
   int ip_width = 45;
   int ip_height = 30;
   int port_width = 70;
   int port_height = 30;

   ui->lineEdit_IP0->setFixedSize(QSize(ip_width, ip_height));
   ui->lineEdit_IP1->setFixedSize(QSize(ip_width, ip_height));
   ui->lineEdit_IP2->setFixedSize(QSize(ip_width, ip_height));
   ui->lineEdit_IP3->setFixedSize(QSize(ip_width, ip_height));

   ui->lineEdit_inputPort->setFixedSize(QSize(port_width, port_height));
   ui->lineEdit_outputPort->setFixedSize(QSize(port_width, port_height));
}

NetworkSettings::~NetworkSettings()
{
    delete ui;
}
