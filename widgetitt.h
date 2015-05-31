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


private:
    Ui::WidgetITT *ui;
};

#endif // WIDGETITT_H
