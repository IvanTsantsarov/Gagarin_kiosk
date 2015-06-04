#ifndef WIDGETITT_H
#define WIDGETITT_H

#include <QWidget>
#include "timer.h"

namespace Ui {
class WidgetITT;
}

class WidgetITT : public QWidget
{
    Q_OBJECT

    Timer mTimer;
public:
    explicit WidgetITT(QWidget *parent = 0);
    ~WidgetITT();

    void startTimer();
    QTime elapsed();

    void setStatus(QString status);

private slots:
    void on_btnInterrupt_clicked();

    void on_btnTechcard_clicked();

private:
    Ui::WidgetITT *ui;
};

#endif // WIDGETITT_H
