#ifndef WidgetProduction_H
#define WidgetProduction_H

#include <QWidget>

namespace Ui {
class WidgetProduction;
}

class WidgetProduction : public QWidget
{
    Q_OBJECT

    int mPalettesCount;
    void addNewPalette();
    void print(int id_production);
    void updateStatus();
public:
    explicit WidgetProduction(QWidget *parent = 0);
    ~WidgetProduction();

    void init();
    void resizeColums();
    void activate();
    void clear();


private slots:
    void on_rowPrint();
    void onPrintPageLoaded(bool ok);

    void on_btnNewPalette_clicked();

    void on_editTestSheets_returnPressed();

    void on_editPrinted_returnPressed();

    void on_editMsg_returnPressed();



private:
    Ui::WidgetProduction *ui;
};

#endif // WidgetProduction_H
