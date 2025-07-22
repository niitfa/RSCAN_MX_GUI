#ifndef DETECTORNAMES_H
#define DETECTORNAMES_H

#include <QStringList>

class DetectorNames
{
public:
    static QStringList list();

    /* names */
    const QString MatrixV1_4x4 = "Матрица 4x4 (на фотодиодах)";
    const QString RMIC = "RMIC";
    /* add new name here */

private:
    QStringList detList = {
        MatrixV1_4x4,
        RMIC
        /* add new name here */
    };

    static DetectorNames & instance();
    DetectorNames();
    DetectorNames(const DetectorNames &) = delete;
    DetectorNames & operator = (const DetectorNames &) = delete;
};

#endif // DETECTORNAMES_H
