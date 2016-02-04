#include <QGestureEvent>
#include <QSwipeGesture>
#include <QScroller>


#include "formtasks.h"
#include "ui_formtasks.h"
#include "mainwindow.h"


FormTasks::FormTasks(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormTasks)
{
    ui->setupUi(this);

    // CommonGUI::setButtonSyle(ui->btnAccept, 22);
    CommonGUI::setButtonSyle(ui->btnAccept, 22, false);
    CommonGUI::tableSetStyle(ui->table, 16);


    ui->editNote->setFrameShape(QFrame::NoFrame);
    ui->editNote->setFrameShadow(QFrame::Plain);


    CommonGUI::setFont(ui->labelNote, 20, true);
    CommonGUI::setTransparentSyle(ui->labelNote);

    CommonGUI::setFont(ui->editNote, 20);
    CommonGUI::setTransparentSyle(ui->editNote);

    CommonGUI::tableCreateColumns( ui->table, "Клиент|Продукт|Мат.|Предх.|Следв.|Тираж|Ост.|Експед." );
    registerTable(ui->table);

    QScroller::grabGesture( ui->table, QScroller::LeftMouseButtonGesture );
    grabGesture(Qt::SwipeGesture);
    grabGesture(Qt::PanGesture);
    grabGesture(Qt::PinchGesture);
    setAttribute(Qt::WA_AcceptTouchEvents);

}

FormTasks::~FormTasks()
{
    delete ui;
}

void FormTasks::init()
{
    Common::setDateTimeFormat("dd.MM.yy");
    SqlTools::tableFill( ui->table,
                      "SELECT t.id, t.op_prev, c.name, t.product, m.name, opp.name, opn.name, t.quantity, t.remains, t.dt_exped "
                      "FROM task AS t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "LEFT JOIN operation as opp ON t.op_prev = opp.id "
                      "LEFT JOIN operation as opn ON t.op_next = opn.id "
                      "WHERE t.id_machine = ? AND t.status = 1 "
                      "ORDER by dt",
                       Sql::ARGS1(gpMainWindow->getMachineId()),
                        2, true );

    ui->labelNote->hide();
    ui->editNote->hide();
    ui->editNote->setText("");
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
    int op_prev = CommonGUI::tableGetItemData(selItems.at(1)).toInt();

    gpMainWindow->taskAssigned(taskId, orderName, clientName, op_prev > 1);
}

void FormTasks::on_table_currentItemChanged(QTableWidgetItem *current, QTableWidgetItem *previous)
{
    ui->editNote->setText("");

    if(!current)
        return;

    int id_task = CommonGUI::tableGetItemData(ui->table->item(current->row(), 0)).toInt();

    SqlResult r = gpSql->queryFast( "SELECT t.note "
                                    "FROM task AS t "
                                    "WHERE t.id_machine = ? AND t.status = 1 AND t.id = ?",
                                    Sql::ARGS2(gpMainWindow->getMachineId(), id_task) );

    if( r.isError())
        return;

    QString note = r.byIndex(0).toString();

    ui->labelNote->setVisible(!note.isEmpty());
    ui->editNote->setVisible(!note.isEmpty());
    ui->editNote->setText(note);
}
