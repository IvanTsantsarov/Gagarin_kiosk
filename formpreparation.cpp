#include "formpreparation.h"
#include "ui_formpreparation.h"
#include "widgetchecklist.h"
#include "widgetitt.h"
#include "mainwindow.h"

FormPreparation::FormPreparation(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormPreparation)
{
    ui->setupUi(this);

    mChecklist = new WidgetChecklist(this);
    mButtons = new WidgetITT(this);

    ui->layoutAdd->addWidget(mChecklist);
    ui->layoutAdd->addWidget(mButtons);

    CommonGUI::setButtonSyle(ui->btnEnd, 22, false);
}

FormPreparation::~FormPreparation()
{
    delete ui;
}

void FormPreparation::init()
{
    mButtons->startTimer();
    mChecklist->fillFromDB(gpMainWindow->getMachineType(), 0);
}

void FormPreparation::activate()
{

}

void FormPreparation::deactivate()
{

}

void FormPreparation::clear()
{
    mChecklist->fillFromDB(gpMainWindow->getMachineType(), 0);
}

void FormPreparation::activatingFinished()
{

}

void FormPreparation::on_btnEnd_clicked()
{
    // TODO: uncomment next to check for all checks
#ifndef QT_DEBUG
    if( !mChecklist->hasAllChecks() )
    {
        MessageBox::error("Липсващи въпроси", "Моля, прочетете внимателно всички изисквания и ги маркирайте!");
        return;
    }
#endif

    if( !MessageBox::question("Старт на производство?", "Приключихте подготовката и желаете да преминете към производство?"))
        return;

    gpMainWindow->startProduction();
}
