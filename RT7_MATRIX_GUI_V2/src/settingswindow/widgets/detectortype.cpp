#include "detectortype.h"
#include "ui_detectortype.h"
#include "detectornames.h"
#include "settings.h"

DetectorType::DetectorType(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DetectorType)
{
    ui->setupUi(this);

    this->underlineTitle();
    this->addDetectorLabel(DetectorNames::list());
}

DetectorType::~DetectorType()
{
    delete ui;
}

void DetectorType::applySettings()
{
    Settings::set(Settings::Key::Type, Settings::Section::Detector) =
            ui->comboBox_detectorType->currentText();
}

void DetectorType::show()
{
    QWidget::show();
    this->showType();
}

void DetectorType::addDetectorLabel(const QString& str)
{
    ui->comboBox_detectorType->addItem(str);
}

void DetectorType::addDetectorLabel(const QStringList& strList)
{
    for(auto str : strList)
    {
        this->addDetectorLabel(str);
    }
}

void DetectorType::underlineTitle()
{
    ui->label_title->font();
    QFont font = ui->label_title->font();
    font.setUnderline(true);
    font.setWeight(QFont::Weight::Normal);
    ui->label_title->setFont(font);
}

void DetectorType::showType()
{
    QString target = Settings::get(Settings::Key::Type, Settings::Section::Detector).toString();
    int index = ui->comboBox_detectorType->findText(target);
    if(index != -1)
    {
        ui->comboBox_detectorType->setCurrentIndex(index);
    }
}
