#ifndef MESSAGEBOX_H
#define MESSAGEBOX_H

#include <QDialog>

namespace Ui {
class MessageBox;
}

class MessageBox : public QDialog
{
    Q_OBJECT

    void setVisible(bool visible);
    void animate1();
public:
    explicit MessageBox(QWidget *parent = 0);
    ~MessageBox();

    void showInfo(QString text);

    static void info(QString text);
private:
    Ui::MessageBox *ui;

};

#endif // MESSAGEBOX_H
