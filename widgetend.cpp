#include "widgetend.h"
#include "ui_widgetend.h"
#include "tools.h"
#include "messagebox.h"

WidgetEnd::WidgetEnd(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetEnd)
{
    ui->setupUi(this);
    CommonGUI::setTransparentSyle(this);

    CommonGUI::setFont(ui->editWastedIn, 22);
    CommonGUI::setFont(ui->editWastedRecycled, 22);
    CommonGUI::setFont(ui->labelWastedIn, 22);
    CommonGUI::setFont(ui->labelWastedRecycled, 22);
    CommonGUI::setFont(ui->editWastedControl, 22);
    CommonGUI::setFont(ui->labelWastedControl, 22);
    CommonGUI::setFont(ui->editRawMaterial, 22);
    CommonGUI::setFont(ui->labelRawMaterial, 22);
}

WidgetEnd::~WidgetEnd()
{
    delete ui;
}

void WidgetEnd::init()
{

}

void WidgetEnd::activate()
{
    // TODO: show statistics
    // SqlResult r = gpSql->queryFast()
}

void WidgetEnd::deactivate()
{

}

void WidgetEnd::clear()
{
    ui->editWastedIn->clear();
    ui->editWastedRecycled->clear();
    ui->editRawMaterial->clear();
}

void WidgetEnd::activatingFinished()
{
    ui->editWastedIn->showKeyboard();
}

void WidgetEnd::obtainFocus()
{
    ui->editWastedIn->showKeyboard();
}

bool WidgetEnd::checkValues()
{
    if( ui->editWastedIn->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на наранените!");
        ui->editWastedIn->showKeyboard();
        return false;
    }

    if( ui->editWastedControl->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на контролните!");
        ui->editWastedControl->showKeyboard();
        return false;
    }

    if( ui->editWastedRecycled->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на макулатурите!");
        ui->editWastedRecycled->showKeyboard();
        return false;
    }

    if( ui->editRawMaterial->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете количеството изразходвана суровина!");
        ui->editRawMaterial->showKeyboard();
        return false;
    }

    return true;
}

int WidgetEnd::getWasteRecycled()
{
    int value = QVariant(ui->editWastedRecycled->text()).toInt();
    ui->editWastedRecycled->setText(QVariant(value).toString());
    return value;

}

int WidgetEnd::getWasteIn()
{
    int value = QVariant(ui->editWastedIn->text()).toInt();
    ui->editWastedControl->setText(QVariant(value).toString());
    return value;
}

int WidgetEnd::getWasteControl()
{
    int value = QVariant(ui->editWastedRecycled->text()).toInt();
    ui->editWastedRecycled->setText(QVariant(value).toString());
    return value;

}

float WidgetEnd::getRawMaterial()
{
    float value = QVariant(ui->editRawMaterial->text()).toFloat();
    ui->editWastedRecycled->setText(QVariant(value).toString());
    return value;
}

