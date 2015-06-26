#ifndef WIDGETCHECKLIST_H
#define WIDGETCHECKLIST_H

#include <QWidget>
#include "globals.h"

namespace Ui {
class WidgetChecklist;
}

class QPushButton;

struct ChecklistItem
{
    QPushButton* mCheck;
    bool mIsOptional;
};

class WidgetChecklist : public QWidget
{
    Q_OBJECT

    QList<ChecklistItem> mItems;

    void clearItems();
public:
    explicit WidgetChecklist(QWidget *parent = 0);
    ~WidgetChecklist();

    bool fillFromDB(MachineType machineType, int phase );
    bool hasAllChecks();

private:
    Ui::WidgetChecklist *ui;
};

#endif // WIDGETCHECKLIST_H
