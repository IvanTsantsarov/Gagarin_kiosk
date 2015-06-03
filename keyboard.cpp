#include "keyboard.h"
#include "buttonkbd.h"
#include "mainwindow.h"
#include "tools.h"
#include <QLineEdit>
#include <QPropertyAnimation>
#include <QLayout>

Keyboard::Keyboard()
{
    mCanShow = true;
    mLineEdit = NULL;
    setStyleSheet("background-color:#FFFFFF");
    setFocusPolicy(Qt::NoFocus);
    setWindowFlags(Qt::Popup);

    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(onUpdatePosition()));

    mTimer.start(200);

}

Keyboard::~Keyboard()
{
}


bool Keyboard::setLineEdit(QLineEdit *lineEdit)
{
    if( !mCanShow )
        return false;

    if( lineEdit && mLineEdit == lineEdit)
    {
        if( !isVisible())
            show();
        return true;
    }

    mLineEdit = lineEdit;

    if( !mLineEdit || !mLineEdit->isVisible())
    {
        hide();
        return true;
    }

    bool isVisibleAlready = isVisible();

    setParent(lineEdit);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setFocusPolicy(Qt::NoFocus);
    show();

    if( !isVisibleAlready)
    {
        move( mLineEdit->pos().x(), gpMainWindow->pos().y() + gpMainWindow->height() );
        CommonGUI::widgetFade(this, true, 400);
    }

    CommonGUI::widgetSlideBeneath(this, mLineEdit);

    return true;
}

void Keyboard::buttonClicked(ButtonKBD *btn)
{
    QString editText = mLineEdit->text();
    QString btnText = btn->text();

    if( btnText == "clr" )
    {
        editText = "";
    }else

    if( btnText == "hd" )
    {
        mCanShow = false;
        QTimer::singleShot(200, this, SLOT(onCanShowElapsed()));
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
    mLineEdit->setFocus();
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

void Keyboard::onUpdatePosition()
{
    if( !mLineEdit || !mLineEdit->isVisible())
    {
        hide();
        return;
    }

    if(isVisible())
    {
        CommonGUI::widgetSlideBeneath(this, mLineEdit);
    }
}

void Keyboard::onCanShowElapsed()
{
    mCanShow = true;
}
