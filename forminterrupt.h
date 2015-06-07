#ifndef FORMINTERRUPT_H
#define FORMINTERRUPT_H

#include "formscreen.h"
#include "timer.h"

namespace Ui {
class FormInterrupt;
}

class FormInterrupt : public FormScreen
{
    Q_OBJECT

    Timer mTimer;

    void updateReasons();
    bool checkReasons();
public:
    explicit FormInterrupt(QWidget *parent, QString title);
    ~FormInterrupt();

    void init();
    void activate();
    void deactivate();
    void clear();
    void activatingFinished();

    QString getReason();
    QString getCommonReason();
    QString getAllReasons();


private slots:
    void on_btnContinueTask_clicked();

    void on_btnCancelTask_clicked();

    void on_btnAddReason_clicked();

private:
    Ui::FormInterrupt *ui;
};

#endif // FORMINTERRUPT_H
