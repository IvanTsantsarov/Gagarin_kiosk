#ifndef FORMPOPUPIMAGES_H
#define FORMPOPUPIMAGES_H

#include <QWidget>

namespace Ui {
class FormPopupImages;
}

class FormPopupImages : public QWidget
{
    Q_OBJECT

public:
    explicit FormPopupImages(QWidget *parent = 0);
    ~FormPopupImages();

    void popup();
    void load(int id_task);

private slots:
    void on_btnClose_clicked();

private:
    Ui::FormPopupImages *ui;
};

#endif // FORMPOPUPIMAGES_H
