#ifndef NETWORKSETTINGS_H
#define NETWORKSETTINGS_H

#include <QWidget>

namespace Ui {
class NetworkSettings;
}

class NetworkSettings : public QWidget
{
    Q_OBJECT

public:
    explicit NetworkSettings(QWidget *parent = nullptr);
    ~NetworkSettings();

private:
    Ui::NetworkSettings *ui;
};

#endif // NETWORKSETTINGS_H
