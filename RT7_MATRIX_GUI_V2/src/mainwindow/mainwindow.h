#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include "statusled.h"
#include "controlbutton.h"
#include "framelist.h"

/*
 * 1) сделать производный от QListWidgetItem класс, хранящий данные изображения
 * 2) хранение и отображение иконки в QListWidget
 * 3) ввод ip / портов
 * 4) выбор типа матрицы
 * 5) интерполяция
 * 6) первоначальная компоновка
 * 7) QCustomPlot - для отрисовки диаграммы
 * 8) иконки кнопки подключиться / старт / стоп (приоритет!!!!!)
 * 9) отображение значения под курсором  - реализуемо (гугли "qcustomplot value on mouse over")
 * 10) уточни количество кнопок!!!!
 */

/*
 * notes:
 * 1) Поведение кнопки над диаграммой прописывать в ф-ции clicked()
 * производных классов ControlButtonState, отрисовку - в ф-цию draw()
 */


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    /* User getters */
    StatusLED* getStatusLED();
    ControlButton* getConnectButton();
    ControlButton* getLaunchButton();
    /* ------------ */

private slots:
    void on_listWidget_frames_itemClicked(QListWidgetItem *item);    
    void on_pushButton_connect_clicked();
    void on_pushButton_launch_clicked();
    void on_pushButton_clear_clicked();
    void on_pushButton_add_clicked();

private:
    Ui::MainWindow *ui;
    StatusLED* statusLED = nullptr;
    ControlButton* connectButton = nullptr;
    ControlButton* launchButton = nullptr;
    FrameList* frameList = nullptr;

};

#endif // MAINWINDOW_H
