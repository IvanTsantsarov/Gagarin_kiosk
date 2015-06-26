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
    explicit FormTasks(QWidget *parent, QString title);
    ~FormTasks();

    void init();
    void activate();
    void deactivate();
    void clear();
    void activatingFinished();

private slots:
    void on_btnAccept_clicked();

    void on_table_currentItemChanged(QTableWidgetItem *current, QTableWidgetItem *previous);

private:
    Ui::FormTasks *ui;
};

#endif // FORMTASKS_H
