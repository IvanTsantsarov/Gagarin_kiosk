#ifndef FORMLOGIN_H
#define FORMLOGIN_H

#include "formscreen.h"


namespace Ui {
class FormLogin;
}

class FormLogin : public FormScreen
{
    Q_OBJECT


public:
    explicit FormLogin(QWidget *parent, QString title);
    ~FormLogin();

    void init();
    void activate();
    void deactivate();
    void clear();
    void activatingFinished();

private slots:
    void on_btn_clicked();

private:
    Ui::FormLogin *ui;
};

#endif // FORMLOGIN_H
