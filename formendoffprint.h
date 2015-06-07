#ifndef FORMENDOFFPRINT_H
#define FORMENDOFFPRINT_H

#include "formscreen.h"

namespace Ui {
class FormEndOffprint;
}

class FormEndOffprint : public FormScreen
{
    Q_OBJECT

public:
    explicit FormEndOffprint(QWidget *parent, QString title);
    ~FormEndOffprint();

    void init();
    void activate();
    void deactivate();
    void clear();
    void activatingFinished();


private slots:
    void on_btnFinish_clicked();

private:
    Ui::FormEndOffprint *ui;
};

#endif // FORMENDOFFPRINT_H
