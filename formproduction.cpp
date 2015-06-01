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

void FormProduction::activate()
{

}

void FormProduction::deactivate()
{

}

void FormProduction::clear()
{

}

void FormProduction::activatingFinished()
{
    if( mWidgetOffprint)
        mWidgetOffprint->resizeColums();
}
