#include "formmenu.h"
#include "ui_formmenu.h"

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
    case mOffset: operationStr = "Печат"; break;
    case tFoil: operationStr = "Щамповане"; break;
    case mCut: operationStr = "Рязане"; break;
    case mSeparate: operationStr = "Отделяне"; break;
    case tFold: operationStr = "Сгъване и лепене"; break;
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
