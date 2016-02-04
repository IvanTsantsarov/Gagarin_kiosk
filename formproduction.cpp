#include "formproduction.h"
#include "ui_formproduction.h"

#include "formscreen.h"
#include "widgetproduction.h"
#include "widgetitt.h"
#include "mainwindow.h"

FormProduction::FormProduction(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormProduction)
{
    ui->setupUi(this);

    CommonGUI::setButtonSyle(ui->btnFinish, 22, false);

    mWidgetProduction = new WidgetProduction(this);
    ui->layoutAdd->addWidget(mWidgetProduction);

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
    mButtons->startTimer();
    mWidgetProduction->init();
}

void FormProduction::activate()
{

}

void FormProduction::deactivate()
{

}

void FormProduction::clear()
{
    mWidgetProduction->clear();
}

void FormProduction::activatingFinished()
{
    mWidgetProduction->activate();

    if( mWidgetProduction)
        mWidgetProduction->resizeColums();
}

void FormProduction::on_btnFinish_clicked()
{
    SqlResult r = gpSql->queryFast("SELECT remains FROM task WHERE id = ?", Sql::ARGS1(gpMainWindow->getTaskId()));
    int remains = r.byName("remains").toInt();
    QString addStr = "Желаете ли да преминете към приключване на тиража?";
    bool isOk = true;

    if( remains > 0)
    {
        addStr = QString("Внимание! Остават още %1 бройки до приключване на тиража! Желаете ли приключване и отчет на тиража?").arg(remains);
        isOk = false;
    }
    else
    if( remains < 0)
    {
        addStr = QString("Внимание! Декларирали сте %1 произведени в повече! Желаете ли приключване и отчет на тиража?").arg(-remains);
        isOk = false;
    }

    SqlResult r2 = gpSql->queryFast("UPDATE task SET status = ? WHERE id=?", Sql::ARGS2(tFinished, gpMainWindow->getTaskId()), false);
    if( r2.isError() )
    {
        MessageBox::error("Системна грешка!", "Моля, изчакайте и опитайте пак или потърсете Администратор за помощ!");
        return;
    }


    if( MessageBox::question("Приключване на тиража?", addStr) )
    {
        gpMainWindow->taskFinish();
    }
}
