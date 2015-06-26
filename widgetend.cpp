#include "widgetend.h"
#include "ui_widgetend.h"
#include "tools.h"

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
}

void WidgetEnd::activatingFinished()
{
    ui->editWastedIn->showKeyboard();
}

int WidgetEnd::getRecycled()
{
    return QVariant(ui->editWastedRecycled->text()).toInt();
}

int WidgetEnd::getWasteIn()
{
    return QVariant(ui->editWastedIn->text()).toInt();
}

int WidgetEnd::getWasteControl()
{
    return QVariant(ui->editWastedRecycled->text()).toInt();
}

void WidgetEnd::on_btnFinish_clicked()
{
/*
    if( ui->editWastedIn->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на наранените бели листове!");
        ui->editWastedIn->showKeyboard();
        return;
    }

    if( ui->editWastedRecycled->text().isEmpty() )
    {
        MessageBox::error("Липсват данни!", "Моля, въведете броя на макулатурите!");
        ui->editWastedRecycled->showKeyboard();
        return;
    }

    if( !MessageBox::question("Запазване на данните?", "Натиснете \"Добре\" за да запазите данните и да преминете към избор на нова задача..."))
        return;

*/
/*
    gpSql->transactionStart("End of Offprint");
    if( !gpSqlTools->production(true, 0, wasteIn, 0, wasteRecycled))
    {
        gpSql->transactionRollback("End of Offprint");
        MessageBox::error("Системна грешка!", "Моля, изчакайте и опитайте пак или потърсете Администратор за помощ!");
        return;
    }

    SqlResult r = gpSql->queryFast("UPDATE task SET status = ? WHERE id=?", Sql::ARGS2(tFinished, gpMainWindow->getTaskId()));
    if( r.isError() )
    {
        gpSql->transactionRollback("End of Offprint");
        MessageBox::error("Системна грешка!", "Моля, изчакайте и опитайте пак или потърсете Администратор за помощ!");
    }

    gpSql->transactionCommit("End of Offprint");

    gpMainWindow->taskNew();
*/
}
