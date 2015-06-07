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
    CommonGUI::setFont(ui->labelWastedRecycled, 22);
    CommonGUI::setButtonSyle(ui->btnFinish, 22);
}

FormEndOffprint::~FormEndOffprint()
{
    delete ui;
}

void FormEndOffprint::init()
{

}

void FormEndOffprint::activate()
{
    // TODO: show statistics
    // SqlResult r = gpSql->queryFast()
}

void FormEndOffprint::deactivate()
{

}

void FormEndOffprint::clear()
{
    ui->editWastedIn->clear();
    ui->editWastedRecycled->clear();
}

void FormEndOffprint::activatingFinished()
{
    ui->editWastedIn->showKeyboard();
}

void FormEndOffprint::on_btnFinish_clicked()
{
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


    int wasteIn = QVariant(ui->editWastedIn->text()).toInt();
    int wasteRecycled = QVariant(ui->editWastedRecycled->text()).toInt();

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
}
