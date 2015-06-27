#include "widgetitt.h"
#include "ui_widgetitt.h"
#include "tools.h"
#include "messagebox.h"
#include "mainwindow.h"

WidgetITT::WidgetITT(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetITT)
{
    ui->setupUi(this);

    CommonGUI::setTransparentSyle(this);

    CommonGUI::setFont( ui->btnTechcard  ,22);
    CommonGUI::setFont( ui->btnInterrupt ,22);
    CommonGUI::setFont( ui->timer  ,22);
    CommonGUI::setFont( ui->labelStatus  ,22);

    mTimer.setLabel(ui->timer);
}

WidgetITT::~WidgetITT()
{
    delete ui;
}

void WidgetITT::startTimer()
{
    mTimer.start();
}

QTime WidgetITT::elapsed()
{
    return mTimer.elapsed();
}

void WidgetITT::setStatus(QString status)
{
    ui->labelStatus->setText(status);
}

void WidgetITT::on_btnInterrupt_clicked()
{
    gpMainWindow->interrupt();
}

void WidgetITT::on_btnTechcard_clicked()
{
    gpMainWindow->showImages();
}
