#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "formnumpad.h"
#include "formqwerty.h"
#include "timer.h"

class FormScreen;
class FormLogin;
class FormTasks;


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

    QIcon mIcon;
    QTimer mTimer;

    bool mIsLogged;
    bool mIsFirstConnection;
    int mWorkerId, mMachineId;
    QString mIP, mMachineName, mWorkerName, mWorkerPIN, mTaskDesc;

    Timer mTimeTitle;
    FormNumpad mNumpad;
    FormQwerty mQwerty;
    FormScreen* mScreenCurrent, *mScreenPrev;
    FormLogin* mScreenLogin;
    FormTasks* mScreenTasks;

    void slideToScreen(FormScreen *screen, QString title = QString());

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


    QIcon getIcon(){ return mIcon; }

    int getMachineId(){ return mMachineId; }
    int getWorkerId(){ return mWorkerId; }
    QString getWorkerName(){ return mWorkerName; }
    QString getWorkerPIN(){ return mWorkerPIN; }

    bool isLogged(){ return mIsLogged; }

    FormNumpad& getNumpad(){ return mNumpad; }
    FormQwerty& getQwerty(){ return mQwerty; }

    bool login(int id_worker, QString workerName, QString workerPIN);
    bool logout();

private:
    Ui::MainWindow *ui;

protected slots:
    void updateConnection();
private slots:
    void on_btnExit_clicked();
};

extern MainWindow* gpMainWindow;

#endif // MAINWINDOW_H
