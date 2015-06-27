#ifndef FORMPRODUCTION_H
#define FORMPRODUCTION_H

#include "formscreen.h"

class FormScreen;
class WidgetITT;

namespace Ui {
class FormProduction;
}

class WidgetProduction;

class FormProduction : public FormScreen
{
    Q_OBJECT

    WidgetITT* mButtons;
    WidgetProduction* mWidgetProduction;
public:
    explicit FormProduction(QWidget *parent, QString title);
    ~FormProduction();

    void setStatus(QString status);

    virtual void init();
    virtual void activate();
    virtual void deactivate();
    virtual void clear();
    virtual void activatingFinished();


private slots:
    void on_btnFinish_clicked();

private:
    Ui::FormProduction *ui;
};

#endif // FORMPRODUCTION_H
