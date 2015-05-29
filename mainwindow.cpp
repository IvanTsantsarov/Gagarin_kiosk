#include <QLayout>
#include <QTableWidget>
#include <QSettings>


#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "globals.h"
#include "tools.h"
#include "messagebox.h"

#include "formlogin.h"
#include "formtasks.h"

MainWindow* gpMainWindow = NULL;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mIcon(":/etc/images/icon.png"),
    ui(new Ui::MainWindow)
{
    gpMainWindow = this;
    mIsLogged = false;
    mScreenPrev = mScreenCurrent = NULL;

    mWorkerId = mMachineId = -1;

    ui->setupUi(this);

    ui->btnExit->hide();

    setStyleSheet(Common::fileReadAll(":/etc/style.css"));

    // showFullScreen();
    resize(1024, 700);
    move(0, 0);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowIcon(mIcon);

    CommonGUI::setFont(ui->labelPhase, 22, true);
    ui->labelPhase->setStyleSheet("background-image: url(:/etc/images/none.png); color:#FFFFFF");

    CommonGUI::setFont(ui->labelWorker, 22);
    ui->labelWorker->setStyleSheet("background-image: url(:/etc/images/none.png); color:#084638");
    ui->labelWorker->setText("<Няма активен служител>");

    CommonGUI::setTransparentSyle(ui->status);
    CommonGUI::setFont(ui->status, 12);
    CommonGUI::setTransparentSyle(ui->labelTime);
    CommonGUI::setFont(ui->labelTime, 12);

    gpSql->openFromIniFile(INI_FILE_PATH);

    mScreenLogin = new FormLogin(this);
    mScreenTasks = new FormTasks(this);


    mIsFirstConnection = true;
    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(updateConnection()));
    mTimer.start(1000);

    mTimeTitle.setLabel(ui->labelTime);
}

MainWindow::~MainWindow()
{
    gpSqlTools->log(eQuit);
    delete ui;
}

void MainWindow::slideToScreen(FormScreen *screen, QString title)
{
    Q_ASSERT(screen);

    if( !title.isEmpty())
        ui->labelPhase->setText(title);

    if( screen == mScreenCurrent)
        return;

    if( mScreenCurrent)
    {
        CommonGUI::widgetSlide(mScreenCurrent, mScreenCurrent->pos(), QPoint(mScreenCurrent->width(), mScreenCurrent->pos().y()));
        CommonGUI::widgetFade(mScreenCurrent, false);
        mScreenCurrent->deactivate();
    }


    int y = 100;
    screen->resize(width(), height() - y);

    QPoint dstPoint = QPoint( (width() - screen->width())/2, y );


    if( !mScreenCurrent)
        screen->move(dstPoint);
    else
        CommonGUI::widgetSlide( screen, QPoint( width(), y ), dstPoint );


    CommonGUI::widgetFade(screen, true);

    screen->show();

    mScreenPrev = mScreenCurrent;
    mScreenCurrent = screen;
    mScreenCurrent->activate();
}

bool MainWindow::login(int id_worker, QString workerName, QString workerPIN)
{
    gpSqlTools->log(eLogin);
    mTimeTitle.start();

    mWorkerId = id_worker;
    mWorkerPIN = workerPIN;
    mWorkerName = workerName;

    mNumpad.setLineEdit();

    slideToScreen(mScreenTasks, "Наряд");

    mIsLogged = true;
    ui->btnExit->show();

    return true;
}

bool MainWindow::logout()
{
    gpSqlTools->log(eLogout);
    mTimeTitle.stop();
    mIsLogged = false;
    ui->btnExit->hide();
    ui->labelPhase->setText("Вход");
    return true;
}



void MainWindow::updateConnection()
{
    if(!gpSql->isOpened())
    {
        Common::printInfo("Not connected to DB. Trying to connect...");
        gpSql->openFromIniFile(INI_FILE_PATH);
    }

    if( gpSql->isOpened() )
    {
        if( mIsFirstConnection)
        {
            //gpSql->execFile(":etc/init.sql");
            //gpSql->execFile(":etc/fill.sql");

            mIP = Common::getCurrentIP();
            SqlResult r = gpSql->queryFast("SELECT id, name FROM machine WHERE ip = ?", Sql::ARGS1(mIP));
            mMachineId = r.byName("id").toInt();
            mMachineName = r.byName("name").toString();
            gpSqlTools->log(eStart);

            slideToScreen(mScreenLogin, "Вход");
        }
        mIsFirstConnection = false;
    }

    QString status;
    if( !mMachineName.isEmpty() )
    {
        status.append(QString( "  %1").arg(mMachineName));
        if( !mTaskDesc.isEmpty() )
            status.append(QString(", %1").arg(mTaskDesc));

        ui->status->setText(status) ;

        if( !mWorkerName.isEmpty() )
            ui->labelWorker->setText(mWorkerName);
    }
}

void MainWindow::on_btnExit_clicked()
{
    if( mScreenCurrent == mScreenLogin )
        slideToScreen(mScreenPrev);
    else
        slideToScreen(mScreenLogin, "Изход");
}
