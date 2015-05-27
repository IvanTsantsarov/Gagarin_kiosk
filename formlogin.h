#ifndef FORMLOGIN_H
#define FORMLOGIN_H

#include <QWidget>
#include "formnumpad.h"
#include "formqwerty.h"

namespace Ui {
class FormLogin;
}

class FormLogin : public QWidget
{
    Q_OBJECT

    FormNumpad mNumpad;
    FormQwerty mQwerty;
public:
    explicit FormLogin(QWidget *parent = 0);
    ~FormLogin();

private slots:
    void on_btn_clicked();

    void showNumpad();

private:
    Ui::FormLogin *ui;
};

#endif // FORMLOGIN_H
