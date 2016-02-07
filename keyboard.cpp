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
    mCanShow = true; // again ;)

    mIsUpdatePosition = true;
    mLineEdit = NULL;
    setStyleSheet("background-color:#FFFFFF");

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

    mLineEdit = lineEdit;
    mIsUpdatePosition = true;
    if( !mLineEdit )
    {
        hide();
        return true;
    }

    setParent(mLineEdit);

    if( !isVisible())
    {
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
        setFocusPolicy(Qt::NoFocus);
        move( mLineEdit->mapToGlobal( QPoint((mLineEdit->width()- width()) / 2, mLineEdit->height()) ) );
        show();
        CommonGUI::widgetFade(this, true, 400);
    }else
    {
        CommonGUI::widgetSlideBeneath(this, mLineEdit);
    }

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
        if( btnText.isEmpty() )
            btnText = " ";
        editText = QString( "%1%2").arg(editText).arg(btnText);
    }

    mLineEdit->setText(editText);
}

#include <QSettings>

void Keyboard::initButtons(QLayout* layout)
{
    QSettings settings(INI_FILE_PATH, QSettings::IniFormat);

    int button_cx = settings.value("screen/button_cx").toInt();
    int button_cy = settings.value("screen/button_cy").toInt();
    // int button_min_cy = settings.value("screen/button_min_cx").toInt();
    int button_font = settings.value("screen/button_font").toInt();

    for (int i = 0; i < layout->count(); ++i)
    {
        QPushButton* btn =  (QPushButton*) layout->itemAt(i)->widget();
        CommonGUI::setButtonSyle(btn, button_font, false, false);
        CommonGUI::setFont(btn, button_font);
        btn->setMinimumHeight(button_cy);
        btn->setMinimumWidth(button_cx);
        btn->setStyleSheet("background-image: url(:/etc/images/green.png); color: #FFFFFF");
    }

}

void Keyboard::showUnder(QLineEdit *lineEdit)
{
    if( !lineEdit)
        return;

    mIsUpdatePosition = false;
    mLineEdit = lineEdit;

    setParent(mLineEdit);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setFocusPolicy(Qt::NoFocus);
    move( mLineEdit->mapToGlobal( QPoint(0, mLineEdit->height()) ) );
    show();
    CommonGUI::widgetFade(this, true, 400);
}

void Keyboard::onUpdatePosition()
{
    if(mIsUpdatePosition && isVisible())
    {
        CommonGUI::widgetSlideBeneath(this, mLineEdit);
    }
}

void Keyboard::onCanShowElapsed()
{
    mCanShow = true;
}
