#include <QTimer>
#include "formlogin.h"
#include "ui_formlogin.h"
#include "tools.h"
#include "globals.h"
#include "formnumpad.h"


FormLogin::FormLogin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormLogin)
{
    ui->setupUi(this);
    ui->edit->setEchoMode(QLineEdit::Password);
    CommonGUI::setButtonSyle(ui->btn);


    CommonGUI::setTransparentSyle(ui->edit);
    CommonGUI::setFont( ui->edit, 20 );
    CommonGUI::setFont( ui->btn, 20 );
    CommonGUI::tableSetStyle(ui->table);

    ui->btn->setText("Вход");


    QSqlQuery q = gpSql->query("SELECT id, name, id_internal FROM worker");
    CommonGUI::tableFill(ui->table, q, 1);
    CommonGUI::tableSetTextAligment(ui->table);

    QTimer::singleShot(500, this, SLOT(showNumpad()));
}

FormLogin::~FormLogin()
{
    delete ui;
}

void FormLogin::on_btn_clicked()
{
    //gpSql->execFile(":etc/init.sql");
    //gpSql->execFile(":etc/fill.sql");

    QString pin = ui->edit->text();
    if( pin.isEmpty() )
    {
        CommonGUI::msgOK("Моля, въведете пин код!", this);
        return;
    }


}

void FormLogin::showNumpad()
{
    mNumpad.setLineEdit(ui->edit);
}
