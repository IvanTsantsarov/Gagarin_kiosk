#include <QPropertyAnimation>
#include <QDesktopWidget>
#include <QMovie>

#include "tools.h"
#include "messagebox.h"
#include "mainwindow.h"
#include "ui_messagebox.h"

MessageBox* gWaitMB = NULL;

MessageBox::MessageBox(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageBox)
{
    ui->setupUi(this);
    mIconAnim = NULL;

    mResult = false;

    setStyleSheet( QString("background-color: %1;").arg(GRAY_LIGHT) );

    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowModality(Qt::ApplicationModal);

    ui->title->setStyleSheet( QString("background: %1; color: %2").arg(GREEN_DARK).arg(WHITE) );

    CommonGUI::setButtonSyle(ui->btnOK, 18, true, true);
    CommonGUI::setButtonSyle(ui->btnCancel, 18, true, true);
    CommonGUI::setButtonSyle(ui->btnSend, 18, false, true);
    ui->btnSend->setStyleSheet("background-image: url(:/etc/images/btnsend.png); color: #FFFFFF;");

    CommonGUI::setFont(ui->title, 18, false);
    CommonGUI::setFont(ui->status, 18, true);
    CommonGUI::setFont(ui->statusNote, 14, true);
    CommonGUI::setFont(ui->editChat, 16, true);

    ui->btnSend->hide();
    ui->editChat->hide();

}

MessageBox::~MessageBox()
{
    if( mIconAnim )
        delete mIconAnim;
    delete ui;
}

void MessageBox::animate()
{
    CommonGUI::widgetSlideCenterBottom(this, gpMainWindow, true);
    CommonGUI::widgetFade(this, true);
}

void MessageBox::setVisible(bool visible)
{
    animate();
    QDialog::setVisible(visible);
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

void MessageBox::showWait(QString text, QString note)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/wait.png) no-repeat center center;");
    ui->status->setText(text);
    if( note.isEmpty())
        ui->statusNote->hide();
    else
        ui->statusNote->setText(note);

    ui->btnCancel->hide();
    ui->btnOK->hide();

    show();
}

void MessageBox::showChat(QString text, QString sender)
{
    ui->icon->setStyleSheet("background: url(:/etc/images/chat.png) no-repeat center center;");
    ui->title->setStyleSheet( QString("background: %1; color: %2").arg(BLUE_MSG).arg(WHITE) );
    ui->status->setText(text);
    ui->statusNote->hide();
    ui->title->setText("   " + sender + " написа:");

    ui->btnCancel->hide();
    ui->btnOK->hide();
    ui->btnSend->show();
    ui->editChat->show();

    exec();
}

QString MessageBox::getChatAnswer()
{
    return ui->editChat->text();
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

QString MessageBox::chat(QString text, QString sender)
{
    MessageBox mb;
    mb.showChat(text, sender);
    return mb.getChatAnswer();
}

void MessageBox::warning(QString text, QString note)
{
    MessageBox mb;
    mb.showWarning(text, note);
}

void MessageBox::waitShow(QString text, QString note)
{
    if( !gWaitMB )
    {
        gWaitMB = new MessageBox(gpMainWindow);
        gWaitMB->showWait(text, note);
    }
}

void MessageBox::waitHide()
{
    if( !gWaitMB )
        return;

    gWaitMB->close();
    delete gWaitMB;
    gWaitMB = NULL;
}

void MessageBox::waiting(bool isShow)
{
    if( !isShow)
        hide();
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

void MessageBox::on_editChat_returnPressed()
{
    on_btnSend_clicked();
}

void MessageBox::on_editChat_textChanged(const QString&)
{
    bool isText = !ui->editChat->text().isEmpty();
    ui->btnSend->setEnabled(isText);
}

void MessageBox::on_btnSend_clicked()
{
    if( ui->editChat->text().isEmpty() )
        return;
    close();
}
