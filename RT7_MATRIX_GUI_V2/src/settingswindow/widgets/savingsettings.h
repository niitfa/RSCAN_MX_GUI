#ifndef SAVINGSETTINGS_H
#define SAVINGSETTINGS_H

#include <QWidget>

namespace Ui {
class SavingSettings;
}

class SavingSettings : public QWidget
{
    Q_OBJECT

public:
    explicit SavingSettings(QWidget *parent = nullptr);
    ~SavingSettings();

private:
    Ui::SavingSettings *ui;
};

#endif // SAVINGSETTINGS_H
