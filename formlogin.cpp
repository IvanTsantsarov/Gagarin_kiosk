#include "formlogin.h"
#include "ui_formlogin.h"
#include "tools.h"
#include "globals.h"

FormLogin::FormLogin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormLogin)
{
    ui->setupUi(this);
    ui->edit->setEchoMode(QLineEdit::Password);
    CommonGUI::setButtonSyle(ui->btn);
    CommonGUI::setTransparentSyle(ui->table);
    CommonGUI::setTransparentSyle(ui->edit);
    ui->table->setColumnCount(3);
    ui->table->setRowCount(5);

}

FormLogin::~FormLogin()
{
    delete ui;
}

void FormLogin::on_btn_clicked()
{
    gpSql->execFile(":etc/init.sql");
}
