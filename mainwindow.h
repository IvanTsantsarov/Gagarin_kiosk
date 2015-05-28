#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "formnumpad.h"
#include "formqwerty.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

    QIcon mIcon;
    QTimer mTimer;

    bool mIsFirstConnection;
    int mWorkerId, mMachineId;
    QString mIP, mMachineName, mTaskDesc;

    FormNumpad mNumpad;
    FormQwerty mQwerty;

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


    QIcon getIcon(){ return mIcon; }

    int getMachineId(){ return mMachineId; }
    int getWorkerId(){ return mWorkerId; }

    FormNumpad& getNumpad(){ return mNumpad; }
    FormQwerty& getQwerty(){ return mQwerty; }

    bool login(int id_worker);

private:
    Ui::MainWindow *ui;

protected slots:
    void updateConnection();
};

extern MainWindow* gpMainWindow;

#endif // MAINWINDOW_H
