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
    ui->setupUi(this);
    // showFullScreen();
    resize(1024, 700);
    move(0, 0);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowIcon(mIcon);

/*
    QWidget* w = new QWidget(this);
    w->resize(200, 200);
*/
    QWidget* w = new FormLogin(this);
    ui->centralWidget->layout()->addWidget(w);
    // ui->centralWidget->layout()->removeWidget(w);

    // gpSql->initFromIniFile(INI_FILE_PATH);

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
