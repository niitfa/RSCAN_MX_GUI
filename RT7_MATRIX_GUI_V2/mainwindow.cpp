#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QPainter>

/*
 * 1) cделать производный от QListWidgetItem класс, хранящий данные изображения
 * 2) хранение и отображение иконки в QListWidget
 * 3) ввод ip / портов
 * 4) выбор типа матрицы
 * 5) интерполяция
 * 6) первоначальная компоновка
 * 7) QCustomPlot - для отрисовки диаграммы
 */

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //ui->scrollArea->setWidget(ui->pushButton);
    //ui->scrollArea->setWidget(ui->label);


    for(int i = 0; i < 30; i++)
    {
        QListWidgetItem* item = new QListWidgetItem();
        item->setSizeHint(QSize(item->sizeHint().width(), 60));
        item->setText("item " + QString::fromStdString(std::to_string(i)));

        QIcon icon;
        icon.paint(new QPainter(), QRect());
        item->setIcon(icon);
        item->setWhatsThis("item " + QString::fromStdString(std::to_string(i)));
        ui->listWidget->addItem(item);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item)
{
    ui->lineEdit->setText(item->text());
}

void MainWindow::on_pushButton_clicked()
{
    ui->listWidget->clear();
    ui->lineEdit->clear();
}
