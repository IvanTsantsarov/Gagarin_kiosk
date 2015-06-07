#include "formtasks.h"
#include "ui_formtasks.h"


FormTasks::FormTasks(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormTasks)
{
    ui->setupUi(this);

    // CommonGUI::setButtonSyle(ui->btnAccept, 22);
    CommonGUI::setButtonSyle(ui->btnAccept, 22, false);
    CommonGUI::tableSetStyle(ui->table);

    CommonGUI::tableCreateColumns( ui->table, "Поръчка|Продукт|Материал|Тираж|Остават|Забележки" );
    registerTable(ui->table);
}

FormTasks::~FormTasks()
{
    delete ui;
}

void FormTasks::init()
{
    SqlTools::tableFill( ui->table,
                      "SELECT t.id, c.name, t.product, m.name, t.quantity, t.remains, t.note "
                      "FROM task as t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "WHERE t.id_machine = ? AND t.status = 1 "
                      "ORDER by dt",
                       Sql::ARGS1(gpMainWindow->getMachineId()),
                        1 );

}

void FormTasks::activate()
{
    init();
}

void FormTasks::deactivate()
{

}

void FormTasks::clear()
{

}

void FormTasks::activatingFinished()
{

}

void FormTasks::on_btnAccept_clicked()
{
    QList<QTableWidgetItem*> selItems = ui->table->selectedItems();

    if( selItems.length() < 1 )
    {
        MessageBox::error("Моля, изберете поръчка!", "Кликнете върху ред от таблицата с избраната от Вас поръчка");
        return;
    }


    QString clientName = selItems.at(0)->text();
    QString orderName = selItems.at(1)->text();

    if( !MessageBox::question("Приемане на поръчката?", QString("Желаете ли да приемете избраната от Вас поръчка?: %1 (%2)").arg(orderName).arg(clientName)) )
        return;

    int taskId = CommonGUI::tableGetItemData(selItems.at(0)).toInt();
    gpMainWindow->taskAssigned(taskId, orderName, clientName);
}
