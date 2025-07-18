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

private:
    Ui::DetectorType *ui;
};

#endif // DETECTORTYPE_H
