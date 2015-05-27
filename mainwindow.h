#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QIcon mIcon;
    QTimer mTimer;

    int mWorkerId, mMachineId;
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    QIcon getIcon(){ return mIcon; }

    int getMachineId(){ return mMachineId; }
    int getWorkerId(){ return mWorkerId; }


private:
    Ui::MainWindow *ui;

protected slots:
    void updateConnection();
};

#endif // MAINWINDOW_H
