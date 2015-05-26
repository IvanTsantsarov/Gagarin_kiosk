#ifndef BUTTONKBD_H
#define BUTTONKBD_H

#include <QPushButton>

class ButtonKBD : public QPushButton
{
    Q_OBJECT
public:
    ButtonKBD(QWidget* parent);
    ~ButtonKBD();
protected slots:
    void onClicked();

};

#endif // BUTTONKBD_H
