#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QLayout>
#include <QTableWidget>
#include <QFontDatabase>
#include <QFont>
#include "formlogin.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mIcon(":/etc/icon.png"),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // showFullScreen();
    resize(1024, 700);
    move(0, 0);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);

/*
    QWidget* w = new QWidget(this);
    w->resize(200, 200);
*/
    QWidget* w = new FormLogin(this);
    ui->centralWidget->layout()->addWidget(w);
    // ui->centralWidget->layout()->removeWidget(w);
}

MainWindow::~MainWindow()
{
    delete ui;
}
