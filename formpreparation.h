#ifndef FORMPREPARATION_H
#define FORMPREPARATION_H

#include "formscreen.h"

namespace Ui {
class FormPreparation;
}

class WidgetChecklist;
class WidgetITT;

class FormPreparation : public FormScreen
{
    Q_OBJECT

    WidgetChecklist* mChecklist;
    WidgetITT* mButtons;
public:
    explicit FormPreparation(QWidget *parent, QString title);
    ~FormPreparation();

    void startTimer();

    void activate();
    void deactivate();
    void clear();
    void activatingFinished();


private slots:
    void on_btnEnd_clicked();

private:
    Ui::FormPreparation *ui;
};

#endif // FORMPREPARATION_H
