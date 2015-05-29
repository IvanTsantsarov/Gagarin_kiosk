#include "formtasks.h"
#include "ui_formtasks.h"
#include "tools.h"
#include "sqltools.h"
#include "mainwindow.h"

FormTasks::FormTasks(QWidget *parent) :
    FormScreen(parent),
    ui(new Ui::FormTasks)
{
    ui->setupUi(this);

    CommonGUI::setButtonSyle(ui->btnAccept);
    CommonGUI::tableSetStyle(ui->table);

    CommonGUI::tableCreateColumns( ui->table, "Поръчка|Продукт|Материал|Тираж|Забележки" );


    QSqlQuery q = gpSql->query( "SELECT t.id, c.name, t.product, m.name, t.quantity, t.note "
                      "FROM tasks as t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "WHERE t.id_machine = ? AND t.status = 1 "
                      "ORDER by dt", Sql::ARGS1(gpMainWindow->getMachineId()) );

    CommonGUI::tableFill(ui->table, q, 2 );

}

FormTasks::~FormTasks()
{
    delete ui;
}

void FormTasks::activate()
{

}

void FormTasks::deactivate()
{

}

void FormTasks::clear()
{

}
