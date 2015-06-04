#include "lineedit.h"
#include "mainwindow.h"
#include "tools.h"
#include <QFocusEvent>

LineEdit::LineEdit(bool isOnlyNumbers, QWidget *parent) :
    QLineEdit(parent),
    mIsOnlyNumbers(isOnlyNumbers),
    mIntValidator(0, 9, this)
{
    if( mIsOnlyNumbers)
        setValidator(&mIntValidator);


}

LineEdit::~LineEdit()
{

}

void LineEdit::showKeyboard()
{
    if( mIsOnlyNumbers )
        gpMainWindow->getNumpad().setLineEdit(this);
    else
        gpMainWindow->getQwerty().setLineEdit(this);
}

void LineEdit::focusInEvent(QFocusEvent *e)
{
    QLineEdit::focusInEvent(e);
/*
    if( mIsOnlyNumbers )
        gpMainWindow->getNumpad().setLineEdit(this);
    else
        gpMainWindow->getQwerty().setLineEdit(this);
*/
}

void LineEdit::mousePressEvent(QMouseEvent *event)
{
    if( event->type() != QEvent::MouseButtonPress)
        return;

    if( mIsOnlyNumbers )
        gpMainWindow->getNumpad().setLineEdit(this);
    else
        gpMainWindow->getQwerty().setLineEdit(this);

}

