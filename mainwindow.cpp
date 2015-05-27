#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QLayout>
#include <QTableWidget>
#include <QSettings>
#include "formlogin.h"
#include "globals.h"
#include "tools.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mIcon(":/etc/images/icon.png"),
    ui(new Ui::MainWindow)
{
    mWorkerId = mMachineId = -1;

    ui->setupUi(this);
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


/*
    QWidget* w = new QWidget(this);
    w->resize(200, 200);
*/
    gpSql->openFromIniFile(INI_FILE_PATH);

    QWidget* w = new FormLogin(this);
    ui->centralWidget->layout()->addWidget(w);
    // ui->centralWidget->layout()->removeWidget(w);


    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(updateConnection()));
    mTimer.start(2000);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateConnection()
{
    if(!gpSql->isOpened())
    {
        Common::printInfo("Not connected to DB. Trying to connect...");
        gpSql->openFromIniFile(INI_FILE_PATH);
    }
}
