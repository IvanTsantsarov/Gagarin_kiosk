#ifndef LINEEDIT_H
#define LINEEDIT_H

#include <QLineEdit>
#include <QIntValidator>

class LineEdit : public QLineEdit
{
    bool mIsOnlyNumbers;
    QIntValidator mIntValidator;


public:
    LineEdit(bool isOnlyNumbers = true, QWidget* parent = NULL);
    ~LineEdit();
    void showKeyboard();
protected:
    virtual void focusInEvent( QFocusEvent* e);
    void mousePressEvent ( QMouseEvent * event );
};

#endif // LINEEDIT_H
