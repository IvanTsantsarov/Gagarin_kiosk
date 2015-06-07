#include "formproduction.h"
#include "ui_formproduction.h"

#include "formscreen.h"
#include "widgetprodoffprint.h"
#include "widgetitt.h"

FormProduction::FormProduction(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormProduction)
{
    ui->setupUi(this);

    CommonGUI::setButtonSyle(ui->btnFinish, 22, false);

    mWidgetOffprint = new WidgetProdOffprint(this);
    ui->layoutAdd->addWidget(mWidgetOffprint);

    mButtons = new WidgetITT(this);
    ui->layoutAdd->addWidget(mButtons);
}

FormProduction::~FormProduction()
{
    delete ui;
}

void FormProduction::setStatus(QString status)
{
    mButtons->setStatus(status);
}

void FormProduction::init()
{

}

void FormProduction::activate()
{

}

void FormProduction::deactivate()
{

}

void FormProduction::clear()
{
    mWidgetOffprint->clear();
}

void FormProduction::activatingFinished()
{
    mWidgetOffprint->activate();

    if( mWidgetOffprint)
        mWidgetOffprint->resizeColums();
}

void FormProduction::on_btnFinish_clicked()
{
    SqlResult r = gpSql->queryFast("SELECT remains FROM task WHERE id = ?", Sql::ARGS1(gpMainWindow->getTaskId()));
    int remains = r.byName("remains").toInt();
    QString addStr = "Желаете ли да преминете към приключване и отчет на тиража?";
    bool isOk = true;

    if( remains > 0)
    {
        addStr = QString("Внимание! Остават още %1 листове до приключване на тиража! Желаете ли приключване и отчет на тиража?").arg(remains);
        isOk = false;
    }
    else
    if( remains < 0)
    {
        addStr = QString("Внимание! Декларирали сте %1 изпечатани в повече! Желаете ли приключване и отчет на тиража?").arg(-remains);
        isOk = false;
    }

    if( MessageBox::question("Приключване на тиража?", addStr) )
    {
        gpMainWindow->taskFinish();
    }
}
