#ifndef NETWORKSETTINGS_H
#define NETWORKSETTINGS_H

#include <QWidget>
#include <QString>
#include <QSize>

namespace Ui {
class NetworkSettings;
}

class NetworkSettings : public QWidget
{
    Q_OBJECT

public:
    explicit NetworkSettings(QWidget *parent = nullptr);
    ~NetworkSettings();
    void applySettings();
    void show();

private slots:
    void on_lineEdit_IP0_editingFinished();
    void on_lineEdit_IP1_editingFinished();
    void on_lineEdit_IP2_editingFinished();
    void on_lineEdit_IP3_editingFinished();
    void on_lineEdit_inputPort_editingFinished();
    void on_lineEdit_outputPort_editingFinished();

private:
    Ui::NetworkSettings *ui;

private:
    void underlineTitle();
    void setLineEditSizes(QSize ipLineSize, QSize portLineSize);
    void showIP(const QString&);
    void showInputPort(const uint16_t&);
    void showOutputPort(const uint16_t&);
    void showAll();
    QString validateIPByte(const QString&);
    QString validatePort(const QString&);
};

#endif // NETWORKSETTINGS_H
