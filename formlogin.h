#ifndef FORMLOGIN_H
#define FORMLOGIN_H

#include <QWidget>



namespace Ui {
class FormLogin;
}

class FormLogin : public QWidget
{
    Q_OBJECT

public:
    explicit FormLogin(QWidget *parent = 0);
    ~FormLogin();

protected:
    void showEvent(QShowEvent * event);

private slots:
    void on_btn_clicked();

    void showNumpad();

private:
    Ui::FormLogin *ui;
};

#endif // FORMLOGIN_H
