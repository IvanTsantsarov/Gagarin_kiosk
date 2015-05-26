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
    //CommonGUI::setTransparentSyle(ui->table);
    //ui->table->setStyleSheet("background-image: url(:/etc/images/none.png); QTableWidget::item:selected{ background-color: #084638};");
    //ui->table->setStyleSheet("background-image: url(:/etc/images/none.png); QTableWidget::selection{ background-color: #084638};");

    // TODO
    ui->table->setStyleSheet("background-image: url(:/etc/images/none.png); selection-color: white; selection-background-color: #084638;");


    CommonGUI::setTransparentSyle(ui->edit);

    CommonGUI::setFont( ui->edit, 20 );
    CommonGUI::setFont( ui->btn, 20 );
    CommonGUI::setFont( ui->table );
    CommonGUI::setFont( ui->table->verticalHeader(), 12 );
    CommonGUI::setFont( ui->table->horizontalHeader(), 12 );

    ui->btn->setText("Вход");

    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Text,"#084638");
    palette->setColor(QPalette::Highlight,"#FFFFFF"); // TODO: selection color of the table row
    ui->table->setPalette(*palette);


    QSqlQuery q = gpSql->query("SELECT name, id_internal FROM worker");
    CommonGUI::tableFill(ui->table, q);


}

FormLogin::~FormLogin()
{
    delete ui;
}

void FormLogin::on_btn_clicked()
{
    //gpSql->execFile(":etc/init.sql");
    //gpSql->execFile(":etc/fill.sql");

     mNumpad.setLineEdit(ui->edit);
    //mQwerty.setLineEdit(ui->edit);
}
