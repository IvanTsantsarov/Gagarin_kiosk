#ifndef WidgetEnd_H
#define WidgetEnd_H

#include <QWidget>

namespace Ui {
class WidgetEnd;
}

class WidgetEnd : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetEnd(QWidget *parent);
    ~WidgetEnd();

    void init();
    void activate();
    void deactivate();
    void clear();
    void activatingFinished();

    int getRecycled();
    int getWasteIn();
    int getWasteControl();

private slots:
    void on_btnFinish_clicked();

private:
    Ui::WidgetEnd *ui;
};

#endif // WidgetEnd_H
