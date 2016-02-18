#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QGestureEvent>
#include <QSwipeGesture>

#include "formnumpad.h"
#include "formqwerty.h"
#include "timer.h"
#include "globals.h"

class FormScreen;
class FormLogin;
class FormTasks;
//class FormMenu;
class FormPreparation;
class FormProduction;
class WidgetEnd;
class FormInterrupt;
class FormPopupImages;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

    QIcon mIcon;
    QTimer mTimer, mTimerChat;

    bool mIsLogged, mIsInterrupt, mIsUpdatingSoftware, mHasTasks, mHasPrevOperation;
    bool mIsFirstConnection, mIsDisconectedPrev;
    int mWorkerId, mMachineId, mTaskId;
    QString mIP, mMachineName, mWorkerName, mWorkerPIN, mTaskName, mClientName;
    MachineType mMachineType;

    FormNumpad mNumpad;
    FormQwerty mQwerty;
    FormScreen* mScreenCurrent, *mScreenPrev;
    FormLogin* mScreenLogin;
    FormTasks* mScreenTasks;
    // FormMenu* mScreenMenu;
    FormPreparation* mScreenPreparation;
    FormProduction* mScreenProduction;
    FormInterrupt* mScreenInterrupt;
    FormPopupImages* mPopupImages;

    void initLoginScreen();


    void slideToScreen(FormScreen *screen, QString title = QString());
    void slideToScreenPrev();

    void updateStatus();
    void clearTask();

    int mScreenCX, mScreenCY;
protected:
    bool event(QEvent *event);
    bool gestureEvent(QGestureEvent *event);
    void swipeTriggered(QSwipeGesture *gesture);

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


    QIcon getIcon(){ return mIcon; }

    int getMachineId(){ return mMachineId; }
    MachineType getMachineType(){ return mMachineType; }
    int getWorkerId(){ return mWorkerId; }
    QString getWorkerName(){ return mWorkerName; }
    QString getWorkerPIN(){ return mWorkerPIN; }
    int getTaskId(){ return mTaskId; }

    bool isLogged(){ return mIsLogged; }
    bool isInterrupted(){ return mIsInterrupt; }

    FormNumpad& getNumpad(){ return mNumpad; }
    FormQwerty& getQwerty(){ return mQwerty; }

    bool login(int id_worker, QString workerName, QString workerPIN);
    bool logout();

    bool taskAssigned(int id_task, QString taskName, QString clientName, bool hasPrevOperation);

    bool taskFinish();
    bool taskNew();

    void interrupt();
    void interruptContinue();
    void interruptCancel();

    void startProduction();

    void showImages();

    void checkSoftwareUpdate();

    bool hasTasks(){ return mHasTasks; }

    bool hasPrevOperation(){ return mHasPrevOperation; }

    int getScreenCX(){ return mScreenCX; }
    int getScreenCY(){ return mScreenCY; }
private:
    Ui::MainWindow *ui;

protected slots:
    void updateConnection();
    void updateChat();
private slots:
    void on_btnExit_clicked();
};

extern MainWindow* gpMainWindow;

#endif // MAINWINDOW_H
