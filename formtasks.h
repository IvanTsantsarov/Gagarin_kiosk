#ifndef FORMTASKS_H
#define FORMTASKS_H

#include "formscreen.h"

namespace Ui {
class FormTasks;
}

class FormTasks : public FormScreen
{
    Q_OBJECT

public:
    explicit FormTasks(QWidget *parent = 0);
    ~FormTasks();

    void activate();
    void deactivate();
    void clear();

private:
    Ui::FormTasks *ui;
};

#endif // FORMTASKS_H
