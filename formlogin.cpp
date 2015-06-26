#include <QTimer>
#include <QShowEvent>
#include "formlogin.h"
#include "ui_formlogin.h"
#include "widgetend.h"

FormLogin::FormLogin(QWidget *parent, QString title) :
    FormScreen(parent, title),
    ui(new Ui::FormLogin)
{
    ui->setupUi(this);
    ui->edit->setEchoMode(QLineEdit::Password);
    CommonGUI::setButtonSyle(ui->btn);

    CommonGUI::setFont( ui->label, 22 );
    CommonGUI::setTransparentSyle(ui->label);
    ui->label->hide();

    CommonGUI::setTransparentSyle(ui->edit);
    CommonGUI::setFont( ui->edit, 20 );
    CommonGUI::setFont( ui->btn, 20 );

    CommonGUI::tableCreateColumns(ui->table, "Име|Номер");
    CommonGUI::tableSetStyle(ui->table, 20);

    registerTable(ui->table);

    mWidgetEnd = new WidgetEnd(this);
    ui->layoutWidgetEnd->addWidget(mWidgetEnd);

    mWidgetEnd->hide();

    ui->btn->setText("Вход");
}

FormLogin::~FormLogin()
{
    delete ui;
    ui->layoutWidgetEnd->removeWidget(mWidgetEnd);
    delete mWidgetEnd;
}

void FormLogin::init()
{
    QSqlQuery q = gpSql->query("SELECT id, pin, name, id_internal FROM worker ORDER BY name");
    CommonGUI::tableFill(ui->table, q, 2);
    CommonGUI::tableSetTextAligment(ui->table);
    FormScreen::activate();
}

void FormLogin::activate()
{
}

void FormLogin::deactivate()
{

}

void FormLogin::clear()
{

}

void FormLogin::activatingFinished()
{
    ui->edit->showKeyboard();
}

void FormLogin::on_btn_clicked()
{
    QList<QTableWidgetItem*> selItems = ui->table->selectedItems();

    if( !gpMainWindow->isLogged() )
    {
        if( selItems.length() < 1 )
        {
            MessageBox::error("Моля, изберете служител!", "За да се входирате в системата е нужен да посочите първо акаунт на изброените служители.");
            return;
        }
    }

    QString pin = ui->edit->text();
    if( pin.isEmpty() )
    {
        MessageBox::error("Моля, въведете ПИН код!",
                          !gpMainWindow->isLogged() ?
                          "За да се входирате в системата е нужен Вашият персонален ПИН код." :
                          "За излезете от системата е нужен персоналеният ПИН код на входирания служител." );
        return;
    }

    if( pin.length() != 4 )
    {
        MessageBox::error("Невалиден ПИН код!", "Въведеният от Вас ПИН код е с недостатъчна дължина.");
        return;
    }

    int id_worker = !gpMainWindow->isLogged() ? CommonGUI::tableGetItemData( selItems.at(0) ).toInt() : gpMainWindow->getWorkerId();
    QString workerPIN = !gpMainWindow->isLogged() ? CommonGUI::tableGetItemData( selItems.at(1) ).toString() : gpMainWindow->getWorkerPIN();
    QString workerName = !gpMainWindow->isLogged() ? selItems.at(0)->text() : gpMainWindow->getWorkerName();

    ui->edit->setText("");

    if( pin != workerPIN )
    {
        MessageBox::error("Грешен ПИН код!", QString("Въведеният от Вас ПИН код не съвпада с ПИН кода на: %1").arg(workerName));
        return;
    }

    // sucessful login/logout
    if( !gpMainWindow->isLogged() )
    {
        mWidgetEnd->show();
        ui->table->hide();
        ui->label->show();
        ui->btn->setText("Изход");
        gpMainWindow->login( id_worker, selItems.at(0)->text(), workerPIN );
    }else
    {
        mWidgetEnd->hide();
        ui->table->show();
        ui->label->hide();
        ui->btn->setText("Вход");
        gpMainWindow->logout();
    }
}


