#include <QTimer>
#include <QShowEvent>
#include <QGestureEvent>
#include <QSwipeGesture>
#include <QScroller>

#include "formlogin.h"
#include "mainwindow.h"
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


    QScroller::grabGesture( ui->table, QScroller::LeftMouseButtonGesture );

    // QScroller *scroller = QScroller::scroller(ui->scrollArea);
    // ui->->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);

    grabGesture(Qt::SwipeGesture);
    grabGesture(Qt::PanGesture);
    grabGesture(Qt::PinchGesture);
    setAttribute(Qt::WA_AcceptTouchEvents);
}

FormLogin::~FormLogin()
{
    delete ui;
    ui->layoutWidgetEnd->removeWidget(mWidgetEnd);
    delete mWidgetEnd;
}

void FormLogin::init()
{
    QSqlQuery q = gpSql->query("SELECT id, pin, name, id_internal FROM worker WHERE ? = ANY(machines) AND is_deleted = 'false' ORDER BY name", Sql::ARGS1(gpMainWindow->getMachineId()));
    CommonGUI::tableFill(ui->table, q, 2);
    CommonGUI::tableSetTextAligment(ui->table);
    FormScreen::activate();
}

void FormLogin::activate()
{
    if( gpMainWindow->isLogged() && gpMainWindow->hasTasks() )
        mWidgetEnd->show();
    else
        mWidgetEnd->hide();
}

void FormLogin::deactivate()
{

}

void FormLogin::clear()
{

}

void FormLogin::activatingFinished()
{
    if( gpMainWindow->isLogged() && gpMainWindow->hasTasks() )
        mWidgetEnd->obtainFocus();
    else
        ui->edit->showKeyboard();
}

void FormLogin::on_btn_clicked()
{
    int id_worker;
    QString workerPIN, workerName;

    if( !gpMainWindow->isLogged() )
    {
        // LOGIN
        QList<QTableWidgetItem*> selItems = ui->table->selectedItems();
        if( selItems.length() < 1 )
        {
            MessageBox::error("Моля, изберете служител!", "За да се входирате в системата е нужен да посочите първо акаунт на изброените служители.");
            return;
        }

        id_worker = CommonGUI::tableGetItemData( selItems.at(0) ).toInt();
        workerPIN = CommonGUI::tableGetItemData( selItems.at(1) ).toString();
        workerName = selItems.at(0)->text();

    }else
    {
        if( gpMainWindow->hasTasks() && !checkWaste() )
            return;

        // LOGOUT
        id_worker = gpMainWindow->getWorkerId();
        workerPIN = gpMainWindow->getWorkerPIN();
        workerName = gpMainWindow->getWorkerName();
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


    ui->edit->setText("");

    if( pin != workerPIN )
    {
        MessageBox::error("Грешен ПИН код!", QString("Въведеният от Вас ПИН код не съвпада с ПИН кода на: %1").arg(workerName));
        return;
    }

    // sucessful login/logout
    if( !gpMainWindow->isLogged() )
    {
        // LOGIN
        ui->table->hide();
        ui->label->show();
        ui->btn->setText("Изход");
        gpMainWindow->login( id_worker, workerName, workerPIN );
    }else
    {
        // LOGOUT
        mWidgetEnd->hide();
        ui->table->show();
        ui->label->hide();
        ui->btn->setText("Вход");
        gpMainWindow->logout();
    }
}



bool FormLogin::checkWaste()
{
    if( !mWidgetEnd->checkValues())
        return false;

    int wasteIn = mWidgetEnd->getWasteIn();
    int wasteRecycled = mWidgetEnd->getWasteRecycled();
    int wasteControl = mWidgetEnd->getWasteControl();

    if( !gpSqlTools->production(true, 0, wasteIn, 0, wasteRecycled, wasteControl))
    {
        MessageBox::error("Системна грешка!", "Моля, изчакайте и опитайте пак или потърсете Администратор за помощ!");
        return false;
    }

    return true;
}
