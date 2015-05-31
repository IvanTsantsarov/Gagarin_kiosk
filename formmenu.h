#ifndef FORMMENU_H
#define FORMMENU_H

#include "formscreen.h"

namespace Ui {
class FormMenu;
}

class FormMenu : public FormScreen
{
    Q_OBJECT

public:
    explicit FormMenu(QWidget *parent, QString title);
    ~FormMenu();

    void activate();
    void deactivate();
    void clear();
    void activatingFinished();


private slots:
    void on_btnPrepare_clicked();

    void on_btnProduction_clicked();

    void on_btnFinish_clicked();

    void on_btnCard_clicked();

    void on_btnInterrupt_clicked();

private:
    Ui::FormMenu *ui;
};

#endif // FORMMENU_H
