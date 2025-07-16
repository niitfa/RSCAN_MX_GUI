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

    void clicked();
    void draw();
    void transit(ControlButtonState* state);
    QPushButton* getButton();
    MainWindow* getWindow();
private:
    MainWindow* window = nullptr;
    QPushButton* pushButton = nullptr;
    ControlButtonState* state = nullptr;
};

#endif // CONTROLBUTTON_H
