#ifndef FORMPRODUCTION_H
#define FORMPRODUCTION_H

#include "formscreen.h"

class FormScreen;
class WidgetITT;

namespace Ui {
class FormProduction;
}

class WidgetProdOffprint;

class FormProduction : public FormScreen
{
    Q_OBJECT

    WidgetITT* mButtons;
    WidgetProdOffprint* mWidgetOffprint;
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
