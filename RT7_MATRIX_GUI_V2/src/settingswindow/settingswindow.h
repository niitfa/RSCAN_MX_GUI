#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QDialog>
#include "networksettings.h"
#include "detectortype.h"
#include "savingsettings.h"

namespace Ui {
class SettingsWindow;
}

class SettingsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsWindow(QWidget *parent = nullptr);
    ~SettingsWindow();

private slots:
    void on_pushButton_exit_clicked();

private:
    Ui::SettingsWindow *ui;
    NetworkSettings* networkWidget = new NetworkSettings(this);
    DetectorType* detectorTypeWidget = new DetectorType(this);
    SavingSettings* savingWidget = new SavingSettings(this);

private:
    void addCustomWidget(QWidget*);
};

#endif // SETTINGSWINDOW_H
