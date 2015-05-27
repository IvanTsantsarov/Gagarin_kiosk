#include <QPropertyAnimation>
#include <QDesktopWidget>

#include "tools.h"
#include "messagebox.h"
#include "ui_messagebox.h"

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
}

MessageBox::MessageBox(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageBox)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowModality(Qt::ApplicationModal);

    CommonGUI::setButtonSyle(ui->btnOK);
}

MessageBox::~MessageBox()
{
    delete ui;
}

void MessageBox::showInfo(QString text)
{

}

void MessageBox::info(QString text)
{
    MessageBox mb;
}
