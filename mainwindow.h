#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QIcon mIcon;
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    QIcon getIcon(){ return mIcon; }

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
