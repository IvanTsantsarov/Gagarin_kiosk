#include "forminterrupt.h"
#include "ui_forminterrupt.h"
#include "mainwindow.h"

void FormInterrupt::updateReasons()
{
    QSqlQuery q = gpSql->query("SELECT \"desc\" FROM reason WHERE id_machine = ?", Sql::ARGS1(gpMainWindow->getMachineId()));
    CommonGUI::tableFill(ui->tableCommonReasons, q );
    CommonGUI::tableAdjustColumns(ui->tableCommonReasons);
    CommonGUI::tableSetTextAligment(ui->tableCommonReasons);
}

bool FormInterrupt::checkReasons()
{
    QString reason = getAllReasons();
    if( reason.isEmpty())
    {
        MessageBox::error("Моля попълнете причина!", "Моля изберете причина от таблицата и/или попълнете пояснението!");
        return false;
    }

    return true;
}

FormInterrupt::FormInterrupt(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormInterrupt)
{
    ui->setupUi(this);

    CommonGUI::setTransparentSyle(this);
    CommonGUI::setButtonSyle(ui->btnContinueTask, 22, false);
    CommonGUI::setButtonSyle(ui->btnCancelTask, 22, false);
    CommonGUI::setButtonSyle(ui->btnAddReason, 22);
    CommonGUI::tableSetStyle(ui->tableCommonReasons);
    CommonGUI::tableCreateColumns(ui->tableCommonReasons, "Причина");

    CommonGUI::setFont(ui->labelTable, 16);
    CommonGUI::setFont(ui->labelDesc, 16);
    CommonGUI::setFont(ui->editReason, 18);

    CommonGUI::setFont(ui->labelTimer, 24);
    mTimer.setLabel(ui->labelTimer);
}

FormInterrupt::~FormInterrupt()
{
    delete ui;
}

void FormInterrupt::init()
{

}

void FormInterrupt::activate()
{

}

void FormInterrupt::deactivate()
{

}

void FormInterrupt::clear()
{
    ui->editReason->clear();
}

void FormInterrupt::activatingFinished()
{
    gpMainWindow->getQwerty().showUnder(ui->editReason);
    updateReasons();
    mTimer.start();
}

QString FormInterrupt::getReason()
{
    return ui->editReason->text();
}

QString FormInterrupt::getCommonReason()
{
    QList<QTableWidgetItem*> ls = ui->tableCommonReasons->selectedItems();
    if( ls.count() < 1)
        return QString();

    return ls.first()->text();
}

QString FormInterrupt::getAllReasons()
{
    QString reason = getCommonReason();
    QString note = getReason();

    if(note.isEmpty())
        return reason;

    return QString("%1, %2").arg(reason).arg(note);
}


void FormInterrupt::on_btnContinueTask_clicked()
{
    if( !checkReasons())
        return;

    if( !MessageBox::question("Продължаване на поръчка?", "Желаете да продължите изпълнението на текущата поръчка?"))
        return;

    gpMainWindow->interruptContinue();
}

void FormInterrupt::on_btnCancelTask_clicked()
{
    if( !checkReasons())
        return;

    if( !MessageBox::question("Отказване на поръчката?", "Желаете да откажите изпълнението на текущата поръчка поради невъзможност да продължите работа?"))
        return;

    gpMainWindow->interruptCancel();
}

void FormInterrupt::on_btnAddReason_clicked()
{
    if( !MessageBox::question("Добавяне на причината?", "Желаете да добавите текущата причина към най-често използваните?"))
        return;

    QString reason = ui->editReason->text();
    if( reason.isEmpty())
    {
        MessageBox::error("Липсва пояснение!", "Моля въведете пояснение, което да бъде добавено към таблицата!");
        return;
    }

    SqlResult r = gpSql->queryFast("INSERT INTO reason(id_machine, \"desc\") VALUES(?, ?)", Sql::ARGS2(gpMainWindow->getMachineId(), reason));
    if( r.isError())
    {
        MessageBox::error("Грешка при добавянето!", "Моля опитайте отново след малко или потърсете Администратора за помощ!");
        return;
    }

    ui->editReason->clear();

    updateReasons();
}
