#include "formendoffprint.h"
#include "ui_formendoffprint.h"

FormEndOffprint::FormEndOffprint(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormEndOffprint)
{
    ui->setupUi(this);
    CommonGUI::setTransparentSyle(this);

    CommonGUI::setFont(ui->editWastedIn, 22);
    CommonGUI::setFont(ui->editWastedRecycled, 22);
    CommonGUI::setFont(ui->labelWastedIn, 22);
    CommonGUI::setFont(ui->labelWastedIn, 22);
    CommonGUI::setButtonSyle(ui->btnFinish);
}

FormEndOffprint::~FormEndOffprint()
{
    delete ui;
}

void FormEndOffprint::activate()
{

}

void FormEndOffprint::deactivate()
{

}

void FormEndOffprint::clear()
{

}

void FormEndOffprint::activatingFinished()
{

}

void FormEndOffprint::on_btnFinish_clicked()
{
    if( ui->editWastedIn->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на наранените бели листове!");
        ui->editWastedIn->setFocus();
        return;
    }

    if( ui->editWastedRecycled->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на макулатурите!");
        ui->editWastedRecycled->setFocus();
        return;
    }

    if( !MessageBox::question("Запазване на данните?", "Натиснете \"Добре\" за да запазите данните и да преминете към избор на нова задача..."))
        return;


    int wasteIn = QVariant(ui->editWastedIn->text()).toInt();
    int wasteRecycled = QVariant(ui->editWastedRecycled->text()).toInt();


    if( !gpSqlTools->production(true, 0, wasteIn, 0, wasteRecycled))
    {
        MessageBox::error("Системна грешка!", "Моля, изчакайте и опитайте пак или потърсете Администратор за помощ!");
        return;
    }

    gpMainWindow->taskNew();
}
