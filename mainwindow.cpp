#include <QLayout>
#include <QTableWidget>
#include <QSettings>


#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "formlogin.h"
#include "globals.h"
#include "tools.h"

MainWindow* gpMainWindow = NULL;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mIcon(":/etc/images/icon.png"),
    ui(new Ui::MainWindow)
{
    gpMainWindow = this;

    mWorkerId = mMachineId = -1;

    ui->setupUi(this);

    setStyleSheet(Common::fileReadAll(":/etc/style.css"));

    // showFullScreen();
    resize(1024, 700);
    move(0, 0);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowIcon(mIcon);

    CommonGUI::setFont(ui->labelTask, 22, true);
    ui->labelTask->setStyleSheet("background-image: url(:/etc/images/none.png); color:#FFFFFF");
    ui->labelTask->setText("Вход");

    CommonGUI::setFont(ui->labelWorker, 22);
    ui->labelWorker->setStyleSheet("background-image: url(:/etc/images/none.png); color:#084638");
    ui->labelWorker->setText("<Няма активен служител>");

    CommonGUI::setTransparentSyle(ui->status);
    CommonGUI::setFont(ui->status, 12);

    gpSql->openFromIniFile(INI_FILE_PATH);

    QWidget* w = new FormLogin(this);
    ui->centralWidget->layout()->addWidget(w);
    // ui->centralWidget->layout()->removeWidget(w);

    mIsFirstConnection = true;
    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(updateConnection()));
    mTimer.start(2000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::login(int id_worker)
{
    mWorkerId = id_worker;
    return true;
}

void MainWindow::updateConnection()
{
    if(!gpSql->isOpened())
    {
        Common::printInfo("Not connected to DB. Trying to connect...");
        gpSql->openFromIniFile(INI_FILE_PATH);
    }else
    {
        if( mIsFirstConnection)
        {
            mIP = Common::getCurrentIP();
            SqlResult r = gpSql->queryFast("SELECT id, name FROM machine WHERE ip = ?", Sql::ARGS1(mIP));
            mMachineName = r.byName("name").toString();
            ui->status->setText( QString( "  %1").arg(mMachineName) ) ;
        }

        mIsFirstConnection = false;
    }
}
