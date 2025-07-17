#ifndef CONTROLBUTTON_H
#define CONTROLBUTTON_H

#include <QPushButton>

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
private:
    MainWindow* window = nullptr;
    QPushButton* pushButton = nullptr;
    ControlButtonState* state = nullptr;
};

#endif // CONTROLBUTTON_H
