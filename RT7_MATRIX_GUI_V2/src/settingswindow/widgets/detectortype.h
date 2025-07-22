#ifndef DETECTORTYPE_H
#define DETECTORTYPE_H

#include <QWidget>

namespace Ui {
class DetectorType;
}

class DetectorType : public QWidget
{
    Q_OBJECT

public:
    explicit DetectorType(QWidget *parent = nullptr);
    ~DetectorType();
    void applySettings();
    void show();


private:
    Ui::DetectorType *ui;

private:
    void underlineTitle();
    void addDetectorLabel(const QString&);
    void addDetectorLabel(const QStringList&);
    void showType();
};

#endif // DETECTORTYPE_H
