#include "keyboard.h"
#include "buttonkbd.h"
#include "tools.h"
#include <QLineEdit>
#include <QPropertyAnimation>
#include <QLayout>

Keyboard::Keyboard()
{
    mLineEdit = NULL;
    setStyleSheet("background-color:#FFFFFF");
}

Keyboard::~Keyboard()
{
}


bool Keyboard::setLineEdit(QLineEdit *lineEdit)
{
    mLineEdit = lineEdit;

    setParent(lineEdit);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setFocusPolicy(Qt::NoFocus);
    setFocusProxy(lineEdit);
    setFocus();
    QPoint destPos = mLineEdit->mapToGlobal(QPoint(0, mLineEdit->height()));
    QPoint currPos = pos();
    // move(pos);
    show();

    QPropertyAnimation* anim = new QPropertyAnimation(this, "geometry");
    anim->setDuration(200);// chose the value that fits you
    anim->setStartValue(QRect( currPos, size()) );
    //mAnim->setEasingCurve(QEasingCurve::OutExpo);
    anim->setEasingCurve(QEasingCurve::OutCirc);
    anim->setEndValue(QRect( destPos, size()) );
    anim->start(QPropertyAnimation::DeleteWhenStopped);


    return true;
}

void Keyboard::buttonClicked(ButtonKBD *btn)
{
    QString editText = mLineEdit->text();
    QString btnText = btn->text();

    if( btnText == "hd" )
    {
        hide();
        return;
    }else
    if( btnText == "bs" )
    {
        if( editText.length() < 1)
            return;
        editText = editText.left(editText.length()-1);
    }else
    {
        editText = QString( "%1%2").arg(editText).arg(btnText);
    }

    mLineEdit->setText(editText);
}

void Keyboard::initButtons(QLayout* layout)
{
    for (int i = 0; i < layout->count(); ++i)
    {
        QWidget* w = layout->itemAt(i)->widget();
        CommonGUI::setButtonSyle((QPushButton*)w, 22, false, false);
        CommonGUI::setFont(w, 22);
        w->setStyleSheet("background-image: url(:/etc/images/green.png); color: #FFFFFF");
    }

}
