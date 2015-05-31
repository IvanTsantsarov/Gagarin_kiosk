#include <QCheckBox>
#include "widgetchecklist.h"
#include "ui_widgetchecklist.h"
#include "tools.h"

void WidgetChecklist::clearItems()
{
    foreach(ChecklistItem item, mItems)
    {
        ui->layoutCheckboxes->removeWidget(item.mCheckbox);
        delete item.mCheckbox;
    }

    mItems.clear();
}

WidgetChecklist::WidgetChecklist(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetChecklist)
{
    ui->setupUi(this);
    CommonGUI::setTransparentSyle(this);
    CommonGUI::setTransparentSyle(ui->scrollArea);
    CommonGUI::setTransparentSyle(ui->scrollAreaWidgetContents);

    ui->scrollArea->setFrameShape(QFrame::Box);
    ui->scrollArea->setFrameShadow(QFrame::Plain);

}

WidgetChecklist::~WidgetChecklist()
{
    clearItems();
    delete ui;
}

bool WidgetChecklist::fillFromDB(MachineType machineType, int phase)
{
    clearItems();

    QSqlQuery q = gpSql->query( "SELECT * FROM survey WHERE machine_type = ? AND phase = ?", Sql::ARGS2(machineType, phase) );

    if( Sql::isError(q))
        return false;

    do
    {
        QString text = q.value("desc").toString();
        QCheckBox* cb = new QCheckBox(this);
        cb->setText(text);
        cb->setFocusPolicy(Qt::NoFocus);
        CommonGUI::setTransparentSyle(cb);
        CommonGUI::setFont(cb, 12);

        ui->layoutCheckboxes->addWidget(cb);

        ChecklistItem item;
        item.mCheckbox = cb;
        item.mIsOptional = q.value("optional").toBool();
        mItems.append(item);
    }while(q.next());

    return true;
}

bool WidgetChecklist::hasAllChecks()
{
    foreach(ChecklistItem item, mItems)
    {
        if( !item.mIsOptional && !item.mCheckbox->isChecked() )
            return false;
    }

    return true;
}
