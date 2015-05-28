#include <QPropertyAnimation>
#include <QDesktopWidget>

#include "tools.h"
#include "messagebox.h"
#include "ui_messagebox.h"


MessageBox::MessageBox(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageBox)
{
    ui->setupUi(this);

    mResult = false;

    setStyleSheet( QString("background-color: %1;").arg(GRAY_LIGHT) );

    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowModality(Qt::ApplicationModal);

    ui->title->setStyleSheet( QString("background: %1; color: %2").arg(GREEN_DARK).arg(WHITE) );

    CommonGUI::setButtonSyle(ui->btnOK, 18, true, true);
    CommonGUI::setButtonSyle(ui->btnCancel, 18, true, true);

    CommonGUI::setFont(ui->title, 18, false);
    CommonGUI::setFont(ui->status, 18, true);
    CommonGUI::setFont(ui->statusNote, 14, true);
}

MessageBox::~MessageBox()
{
    delete ui;
}

void MessageBox::animate1()
{
    QSize sz = size();
    QSize scr_sz =  QApplication::desktop()->size();

    QPoint currPos((scr_sz.width() - sz.width()) / 2, scr_sz.height());
    QPoint destPos(currPos.x(), (scr_sz.height() - sz.height()) / 2);

    QPropertyAnimation* anim = new QPropertyAnimation(this, "geometry");
    anim->setDuration(200);// chose the value that fits you
    anim->setStartValue(QRect( currPos, sz) );
    //mAnim->setEasingCurve(QEasingCurve::OutExpo);
    anim->setEasingCurve(QEasingCurve::OutCirc);
    anim->setEndValue(QRect( destPos, sz) );
    anim->start(QPropertyAnimation::DeleteWhenStopped);
}

void MessageBox::setVisible(bool visible)
{
    animate1();
    QWidget::setVisible(visible);
/*
    if( visible)
    {
        QSize sz = ui->status->fontMetrics().boundingRect(ui->status->text()).size();
        sz = QSize( sz.width() + 90, sz.height() + 120);
        resize(sz);
    }
*/
}


void MessageBox::showInfo(QString text, QString note)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/information.png) no-repeat center center;");
    ui->status->setText(text);
    if( note.isEmpty())
        ui->statusNote->hide();
    else
        ui->statusNote->setText(note);

    ui->btnCancel->hide();
    exec();
}

void MessageBox::showQuestion(QString text, QString note)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/question.png) no-repeat center center;");
    ui->status->setText(text);
    if( note.isEmpty())
        ui->statusNote->hide();
    else
        ui->statusNote->setText(note);

    exec();
}

void MessageBox::showError(QString text, QString note)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/error.png) no-repeat center center;");
    ui->status->setText(text);
    if( note.isEmpty())
        ui->statusNote->hide();
    else
        ui->statusNote->setText(note);

    ui->btnCancel->hide();
    exec();
}

void MessageBox::showWarning(QString text, QString note)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/warning.png) no-repeat center center;");
    ui->status->setText(text);
    if( note.isEmpty())
        ui->statusNote->hide();
    else
        ui->statusNote->setText(note);

    ui->btnCancel->hide();
    exec();
}

void MessageBox::info(QString text, QString note)
{
    MessageBox mb;
    mb.showInfo(text, note);
    return;
}

bool MessageBox::question(QString text, QString note)
{
    MessageBox mb;
    mb.showQuestion(text, note);
    return mb.mResult;
}

void MessageBox::error(QString text, QString note)
{
    MessageBox mb;
    mb.showError(text, note);
}

void MessageBox::warninig(QString text, QString note)
{
    MessageBox mb;
    mb.showWarning(text, note);
}

void MessageBox::on_btnOK_clicked()
{
    mResult = true;
    close();
}

void MessageBox::on_btnCancel_clicked()
{
    close();
}
