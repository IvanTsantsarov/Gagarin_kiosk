#include "forminterrupt.h"
#include "ui_forminterrupt.h"

FormInterrupt::FormInterrupt(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormInterrupt)
{
    ui->setupUi(this);

    CommonGUI::setTransparentSyle(this);
    CommonGUI::setButtonSyle(ui->btnContinueTask, 22, false);
    CommonGUI::setButtonSyle(ui->btnCancelTask, 22, false);
    CommonGUI::tableSetStyle(ui->tableCommonReasons);

    CommonGUI::setFont(ui->labelTable, 16);
    CommonGUI::setFont(ui->labelDesc, 16);
}

FormInterrupt::~FormInterrupt()
{
    delete ui;
}

void FormInterrupt::activate()
{

}

void FormInterrupt::deactivate()
{

}

void FormInterrupt::clear()
{

}

void FormInterrupt::activatingFinished()
{
    gpMainWindow->getQwerty().showUnder(ui->editReason);
}

void FormInterrupt::on_btnContinueTask_clicked()
{
    if( !MessageBox::question("Продължаване на поръчка/подготовка?", "Желаете да продължите изпълнението на текущата поръчка/подготовка?"))
        return;

    QString reason = ui->editReason->text();

    if( reason.isEmpty())
    {
        MessageBox::error("Моля попълнете полето за причина!", "Не можете да продължите без да е попълнено полето за причина!");
        return;
    }
}

void FormInterrupt::on_btnCancelTask_clicked()
{
    if( !MessageBox::question("Отказване на поръчката/подготовката?", "Желаете да откажите изпълнението на текущата поръчка/подготовка поради невъзможност да продължите работа?"))
        return;

    QString reason = ui->editReason->text();
    if( reason.isEmpty())
    {
        MessageBox::error("Моля попълнете полето за причина!", "Не можете да продължите без да е попълнено полето за причина!");
        return;
    }
}
