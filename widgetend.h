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

    void obtainFocus();
    bool checkValues();
    int getWasteRecycled();
    int getWasteIn();
    int getWasteControl();
    float getRawMaterial();

private slots:


private:
    Ui::WidgetEnd *ui;
};

#endif // WidgetEnd_H
