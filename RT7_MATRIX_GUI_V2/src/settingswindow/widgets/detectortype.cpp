#include "detectortype.h"
#include "ui_detectortype.h"

DetectorType::DetectorType(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DetectorType)
{
    ui->setupUi(this);

    /* underline widget title */
    ui->label_title->font();
    QFont font = ui->label_title->font();
    font.setUnderline(true);
    font.setWeight(QFont::Weight::Normal);
    ui->label_title->setFont(font);
}

DetectorType::~DetectorType()
{
    delete ui;
}
