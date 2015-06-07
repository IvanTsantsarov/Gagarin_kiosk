#ifndef WIDGETPRODOFFPRINT_H
#define WIDGETPRODOFFPRINT_H

#include <QWidget>

namespace Ui {
class WidgetProdOffprint;
}

class WidgetProdOffprint : public QWidget
{
    Q_OBJECT

    int mPalettesCount;
    void addNewPalette();
    void print(int id_production);
    void updateStatus();
public:
    explicit WidgetProdOffprint(QWidget *parent = 0);
    ~WidgetProdOffprint();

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
    Ui::WidgetProdOffprint *ui;
};

#endif // WIDGETPRODOFFPRINT_H
