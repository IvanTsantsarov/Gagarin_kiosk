#include <QCheckBox>
#include <QPushButton>
#include "widgetchecklist.h"
#include "ui_widgetchecklist.h"
#include "tools.h"

void WidgetChecklist::clearItems()
{
    foreach(ChecklistItem item, mItems)
    {
        ui->layoutCheckboxes->removeWidget(item.mCheck);
        delete item.mCheck;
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

    QString style = "QPushButton{ text-align:left center;} QPushButton:default{ border:none;} QPushButton:pressed{border: 1px solid #084638; } QPushButton:checked{border: 1px solid #00724f; background-image: url(:/etc/images/green.png); color: white;}";
    int index = 1;
    do
    {
        QString text = QString("%1. %2").arg(index++).arg(q.value("desc").toString());

        QPushButton* pb = new QPushButton(this);
        pb->setFlat(true);
        pb->setCheckable(true);
        pb->setText(text);
        pb->setFocusPolicy(Qt::NoFocus);
        pb->setStyleSheet(style);
        pb->setMinimumHeight(30);

        CommonGUI::setFont(pb, 12);

        ui->layoutCheckboxes->addWidget(pb);

        ChecklistItem item;
        item.mCheck = pb;
        item.mIsOptional = q.value("optional").toBool();
        mItems.append(item);
    }while(q.next());

    return true;
}

bool WidgetChecklist::hasAllChecks()
{
    foreach(ChecklistItem item, mItems)
    {
        if( !item.mIsOptional && !item.mCheck->isChecked() )
            return false;
    }

    return true;
}
