#include "savingsettings.h"
#include "ui_savingsettings.h"

SavingSettings::SavingSettings(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SavingSettings)
{
    ui->setupUi(this);

    ui->label_title->font();
    QFont font = ui->label_title->font();
    font.setUnderline(true);
    font.setWeight(QFont::Weight::Normal);
    ui->label_title->setFont(font);
}

SavingSettings::~SavingSettings()
{
    delete ui;
}
