#include <QTimer>
#include <QShowEvent>
#include "formlogin.h"
#include "ui_formlogin.h"
#include "tools.h"
#include "globals.h"
#include "messagebox.h"
#include "mainwindow.h"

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


    QSqlQuery q = gpSql->query("SELECT id, pin, name, id_internal FROM worker");
    CommonGUI::tableFill(ui->table, q, 2);
    CommonGUI::tableSetTextAligment(ui->table);

    QTimer::singleShot(500, this, SLOT(showNumpad()));
}

FormLogin::~FormLogin()
{
    delete ui;
}

void FormLogin::showEvent(QShowEvent *event)
{
    //if( event->type() == QEvent::Show )
    {
        CommonGUI::tableAdjustColumns(ui->table);
    }
}

void FormLogin::on_btn_clicked()
{
    //gpSql->execFile(":etc/init.sql");
    //gpSql->execFile(":etc/fill.sql");

    QList<QTableWidgetItem*> selItems = ui->table->selectedItems();

    if( selItems.length() < 1 )
    {
        MessageBox::error("Моля, изберете служител!", "За да се входирате в системата е нужен да посочите първо акаунт на изброените служители.");
        return;
    }

    QString pin = ui->edit->text();
    if( pin.isEmpty() )
    {
        MessageBox::error("Моля, въведете ПИН код!", "За да се входирате в системата е нужен Вашият персонален ПИН код.");
        return;
    }

    if( pin.length() != 4 )
    {
        MessageBox::error("Невалиден ПИН код!", "Въведеният от Вас ПИН код е с недостатъчна дължина.");
        return;
    }

    int id_worker = CommonGUI::tableGetItemData( selItems.at(0) ).toInt();
    QString pin_worker = CommonGUI::tableGetItemData( selItems.at(1) ).toString();

    if( pin != pin_worker )
    {
        MessageBox::error("Грешен ПИН код!", QString("Въведеният от Вас ПИН код не съвпада с ПИН кода на: %1").arg(selItems.at(0)->text()));
        return;
    }
}

void FormLogin::showNumpad()
{
    gpMainWindow->getQwerty().setLineEdit(ui->edit);
}
