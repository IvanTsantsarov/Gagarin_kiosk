#ifndef FORMINTERRUPT_H
#define FORMINTERRUPT_H

#include "formscreen.h"

namespace Ui {
class FormInterrupt;
}

class FormInterrupt : public FormScreen
{
    Q_OBJECT

public:
    explicit FormInterrupt(QWidget *parent, QString title);
    ~FormInterrupt();

    void activate();
    void deactivate();
    void clear();
    void activatingFinished();

private slots:
    void on_btnContinueTask_clicked();

    void on_btnCancelTask_clicked();

private:
    Ui::FormInterrupt *ui;
};

#endif // FORMINTERRUPT_H
