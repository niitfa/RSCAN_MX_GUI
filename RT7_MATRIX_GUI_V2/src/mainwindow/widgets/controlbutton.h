#ifndef CONTROLBUTTON_H
#define CONTROLBUTTON_H

#include <QPushButton>
#include <QSize>

class MainWindow;
class ControlButtonState;
class ControlButton
{
public:
    ControlButton(MainWindow* window,
                  QPushButton* pushButton,
                  ControlButtonState* state = nullptr);
    ~ControlButton();

    /* State interface */
    void clicked();
    void draw();

    /* Other */
    void hide();
    void show();
    void transit(ControlButtonState* state);
    QPushButton* getButton();
    MainWindow* getWindow();

    void setSize(QSize);
    QSize getSize();
private:
    MainWindow* window = nullptr;
    QPushButton* pushButton = nullptr;
    ControlButtonState* state = nullptr;

    QSize size;
};

#endif // CONTROLBUTTON_H
