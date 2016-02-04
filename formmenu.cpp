#include "formmenu.h"
#include "ui_formmenu.h"
#include "mainwindow.h"

FormMenu::FormMenu(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormMenu)
{
    ui->setupUi(this);

    CommonGUI::setFont( ui->btnCard      ,22);
    CommonGUI::setFont( ui->btnFinish    ,22);
    CommonGUI::setFont( ui->btnInterrupt ,22);
    CommonGUI::setFont( ui->btnPrepare   ,22);
    CommonGUI::setFont( ui->btnProduction,22);
}

FormMenu::~FormMenu()
{
    delete ui;
}

void FormMenu::activate()
{
    QString operationStr;
    switch(gpMainWindow->getMachineType())
    {
    case mtOffprint: operationStr = "Печат"; break;
    case mtHotprint: operationStr = "Топъл печат"; break;
    case mtBonding: operationStr = "„formmenu.cpp"; break;
    case mtPunching: operationStr = "formmenu.cpp"; break;
    case mtPacking: operationStr = "formmenu.cpp"; break;
    case mtStraight: operationStr = "formmenu.cpp"; break;
    case mtWindows: operationStr = "formmenu.cpp"; break;

    default:
        break;
    }

    ui->btnProduction->setText( QString("    2. %1 на тираж").arg(operationStr));
}

void FormMenu::deactivate()
{

}

void FormMenu::clear()
{

}

void FormMenu::activatingFinished()
{

}

void FormMenu::on_btnPrepare_clicked()
{

}

void FormMenu::on_btnProduction_clicked()
{

}

void FormMenu::on_btnFinish_clicked()
{

}

void FormMenu::on_btnCard_clicked()
{

}

void FormMenu::on_btnInterrupt_clicked()
{

}
