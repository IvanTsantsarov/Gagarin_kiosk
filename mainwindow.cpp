#include <QLayout>
#include <QTableWidget>
#include <QSettings>

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "globals.h"
#include "tools.h"
#include "messagebox.h"

#include "formlogin.h"
#include "formtasks.h"
//#include "formmenu.h"
#include "formpreparation.h"
#include "formproduction.h"
#include "widgetend.h"
#include "forminterrupt.h"
#include "formpopupimages.h"

MainWindow* gpMainWindow = NULL;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mIcon(":/etc/images/icon.png"),
    ui(new Ui::MainWindow)
{
    Common::printInfo("===============================================================");
    Common::printInfo("====================== MSD Systems QtKiosk ====================");
    Common::printInfo("===============================================================");
    srand(QTime::fromMSecsSinceStartOfDay(0).msec());

    gpMainWindow = this;
    mIsLogged = false;
    mIsDisconectedPrev = true;
    mScreenPrev = mScreenCurrent = NULL;
    mIsUpdatingSoftware = false;
    mHasTasks = false;

    mTaskId = mWorkerId = mMachineId = -1;

    ui->setupUi(this);

    ui->btnExit->hide();

    setStyleSheet(Common::fileReadAll(":/etc/style.css"));

    QSettings settings(INI_FILE_PATH, QSettings::IniFormat);
    mScreenCX = settings.value("screen/cx").toInt();
    mScreenCY = settings.value("screen/cy").toInt();
    Common::printInfo( QString("Srceen size:").arg(mScreenCX).arg(mScreenCY) );
    setMaximumSize(QSize(mScreenCX, mScreenCY)); // showFullScreen();
    setMinimumSize(QSize(mScreenCX, mScreenCY)); // showFullScreen();
    resize(mScreenCX, mScreenCY); // showFullScreen();
    move(0, 0);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setWindowIcon(mIcon);

    CommonGUI::setFont(ui->labelPhase, 22, true);
    ui->labelPhase->setStyleSheet("background-image: url(:/etc/images/none.png); color:#FFFFFF");

    CommonGUI::setFont(ui->labelWorker, 22);
    ui->labelWorker->setStyleSheet("background-image: url(:/etc/images/none.png); color:#084638");


    CommonGUI::setTransparentSyle(ui->status);
    CommonGUI::setFont(ui->status, 12);
    CommonGUI::setTransparentSyle(ui->labelTime);
    CommonGUI::setFont(ui->labelTime, 12);

    // gpSql->openFromIniFile(INI_FILE_PATH);

    mPopupImages = new FormPopupImages(this);

    mScreenLogin = new FormLogin(this, "Вход");
    mScreenTasks = new FormTasks(this, "Наряд" );
    // mScreenMenu = new FormMenu(this, "Основен панел");
    mScreenPreparation = new FormPreparation(this, "Подготовка");
    mScreenProduction = new FormProduction(this, "Продукция");
    mScreenInterrupt = new FormInterrupt(this, "Прекъсване");

    mIsFirstConnection = true;
    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(updateConnection()));
    mTimer.start(1000);

    QObject::connect(&mTimerChat, SIGNAL(timeout()), this, SLOT(updateChat()));
    mTimerChat.start(2000);
}

MainWindow::~MainWindow()
{
#ifdef QT_DEBUG
    logout();
#endif
    gpSqlTools->log(eQuit);
    delete ui;
}


void MainWindow::slideToScreen(FormScreen *screen, QString title)
{
    Q_ASSERT(screen);

    mNumpad.hide();
    mQwerty.hide();

    if( !title.isEmpty())
        ui->labelPhase->setText(title);
    else
    if( !screen->getTitle().isEmpty())
        ui->labelPhase->setText(screen->getTitle());

    if( screen == mScreenCurrent)
        return;

    if( mScreenCurrent)
    {
        CommonGUI::widgetSlide(mScreenCurrent, mScreenCurrent->pos(), QPoint(-mScreenCurrent->width(), mScreenCurrent->pos().y()));
        mScreenCurrent->deactivate();
    }

    int y = 100;
    screen->resize(width(), height() - y);

    QPoint dstPoint = QPoint( (width() - screen->width())/2, y );


    if( !mScreenCurrent)
        screen->move(dstPoint);
    else
        CommonGUI::widgetSlide( screen, QPoint( width(), y ), dstPoint );

    screen->show();

    mScreenPrev = mScreenCurrent;
    mScreenCurrent = screen;
    mScreenCurrent->activate();
    mScreenCurrent->activateStart(200);
}

void MainWindow::slideToScreenPrev()
{
    slideToScreen(mScreenPrev);
}

bool MainWindow::login(int id_worker, QString workerName, QString workerPIN)
{
    gpSqlTools->log(eLogin);
    if( gpSql->isError(gpSql->queryFast( "UPDATE machine SET worker_id=? WHERE id=?", Sql::ARGS2(id_worker, mMachineId)).getQuery()) )
        return false;

    mWorkerId = id_worker;
    mWorkerPIN = workerPIN;
    mWorkerName = workerName;

    slideToScreen(mScreenTasks);

    mIsLogged = true;
    mHasTasks = false;
    ui->btnExit->show();

    ui->labelWorker->setText(workerName);

    return true;
}

void MainWindow::initLoginScreen()
{
    mWorkerName = mWorkerPIN = "";
    ui->labelWorker->setText("<Няма входиран служител>");
    ui->labelPhase->setText("Вход");
    ui->btnExit->hide();
    mIsLogged = false;
    clearTask();
    mScreenLogin->init();
    mScreenLogin->activate();
}


bool MainWindow::logout()
{
    gpSqlTools->log(eLogout);
    if( gpSql->isError( gpSql->queryFast( "UPDATE machine SET worker_id=0 WHERE id=?", Sql::ARGS1(mMachineId)).getQuery()) )
        return false;

    initLoginScreen();
    return true;
}

bool MainWindow::taskAssigned(int id_task, QString taskName, QString clientName, bool hasPrevOperation)
{
    gpSqlTools->log(eTaskAssigned, id_task);

    MessageBox::info("Започване на подготовка?", "Моля, натиснете \"Добре\" за да стартирате подготовката...");

    gpSqlTools->log(ePreparationStart);

    slideToScreen(mScreenPreparation);
    mScreenPreparation->init();
    mPopupImages->load(id_task);

    mTaskId = id_task;
    mTaskName = taskName;
    mClientName = clientName;
    mHasPrevOperation = hasPrevOperation;

    updateStatus();

    return true;
}

bool MainWindow::taskFinish()
{
    gpSqlTools->log(eTaskFinished, mTaskId);
    taskNew();
    return true;
}

bool MainWindow::taskNew()
{
    clearTask();
    slideToScreen(mScreenTasks);
    return true;
}

void MainWindow::interrupt()
{
    if( !MessageBox::question("Прекъсване?", "Желаете да прекъснете текущия процес по технически или други причини?"))
        return;

    mIsInterrupt = true;
    gpSqlTools->log(eInterruptStart);
    mScreenInterrupt->clear();
    slideToScreen(mScreenInterrupt);
    ui->btnExit->hide();
}

void MainWindow::interruptContinue()
{
    gpSqlTools->log(eInterruptEnd, 0, mScreenInterrupt->getAllReasons());
    mScreenPreparation->clear();
    slideToScreenPrev();
    mIsInterrupt = false;
    ui->btnExit->show();
}

void MainWindow::interruptCancel()
{
    gpSqlTools->log(eInterruptEnd, 0, mScreenInterrupt->getAllReasons());
    gpSqlTools->log(eTaskCancel);
    slideToScreen(mScreenTasks);
    mIsInterrupt = false;
    ui->btnExit->show();
    clearTask();
}

void MainWindow::clearTask()
{
    mTaskId = -1;
    mClientName = mTaskName = "";
    updateStatus();
    mScreenProduction->clear();
    // mScreenEndOffprint->clear();
}


void MainWindow::startProduction()
{
    gpSqlTools->log(ePreparationEnd);
    slideToScreen(mScreenProduction);
    mScreenProduction->init();
    mHasTasks = true;
}

void MainWindow::showImages()
{
    mPopupImages->popup();
}



void MainWindow::updateConnection()
{
    if( mIsUpdatingSoftware )
    {
        return;
    }

    QString dateString = QDateTime::currentDateTime().toString("d MMM, hh:mm");
    QString versionString = QString("v%1").arg(Common::getVersionString()) ;
    QString allString;

    allString.append(dateString);
    allString.append(" | ");
    allString.append(versionString);
    allString.append("    ");

    ui->labelTime->setText(allString);

    if(!gpSql->isOpened())
    {
        Common::printInfo("Not connected to DB. Trying to connect...");
        gpSql->openFromIniFile(INI_FILE_PATH);
        MessageBox::waitShow("Свързване към сървъра...", QString("Свързване с Postgre базата данни на адрес:%1 и порт:%2").arg(gpSql->getHost()).arg(gpSql->getPort()));
        Common::processSystemEvents();
        mIsDisconectedPrev = true;
    }

    if( gpSql->isOpened() )
    {
        MessageBox::waitHide();

        if( mIsFirstConnection)
        {
            gpSqlTools->log(eStart);

            QString macAddr;

#ifdef QT_DEBUG
            // IN DEBUG MODE CHOOSE FIRST FREE IP AND RETURN IT
            // TO ALLOW LOGIN MULTIPLE MACHINES ON THE SAME PC
            SqlResult rip = gpSql->queryFast("SELECT * FROM machine WHERE worker_id=0 ORDER BY id LIMIT 1");
            mIP = rip.byName("ip").toString();

            mMachineId = rip.byName("id").toInt();
            mMachineName = rip.byName("name").toString();
            mMachineType = (MachineType) rip.byName("type").toInt();

            // generate random mac
            for( int i = 0; i < 6; i ++)
            {
                QString sd = QString("%1").arg(Common::randInt(0, 255), 2, 16, QChar('0'));
                macAddr.append(sd.toUpper());
                if( i != 5)
                    macAddr.append(":");
            }

            SqlResult rw = gpSql->queryFast( QString("SELECT id, name, pin FROM worker WHERE %1 = ANY(machines) ORDER BY id LIMIT 1")
                                             .arg(mMachineId) );

            if( rw.rowsCount() )
            {
                login(rw.byIndex(0).toInt(), rw.byIndex(1).toString(), rw.byIndex(2).toString());
                gpSql->queryFast("UPDATE machine SET \"mac\" = ? WHERE id = ?", Sql::ARGS2(macAddr, mMachineId), false);
                Common::printInfo(QString("====> CONNECTED AS \"%1\"(%2) on \"%3\" ===").arg(mMachineName).arg(mMachineId).arg(mIP));
            }
#else

            mIP = Common::getCurrentIP(&macAddr);

            SqlResult r = gpSql->queryFast("SELECT id, name, type FROM machine WHERE ip = ?", Sql::ARGS1(mIP));
            if( r.rowsCount() > 0 )
            {
                mMachineId = r.byName("id").toInt();
                mMachineName = r.byName("name").toString();
                mMachineType = (MachineType) r.byName("type").toInt();
                r = gpSql->queryFast("UPDATE machine SET \"mac\" = ? WHERE id = ?", Sql::ARGS2(macAddr, mMachineId), false);
            }else
            {
                Common::printError(QString("====> CANNOT OBTAIN MACHINE ON IP \"%1\" ===").arg(mIP));
                MessageBox::error( "Нерегистриран таблет!", QString("Текущият таблет с MAC:\"%1\" и IP:\"%2\" няма асоциация към машина в базата данни!").arg(macAddr).arg(mIP));
                return;
            }

            Common::printInfo(QString("====> CONNECTED AS \"%1\"(%2) on \"%3\" ===").arg(mMachineName).arg(mMachineId).arg(mIP));

            mScreenInterrupt->init();
            initLoginScreen();
            slideToScreen(mScreenLogin);
#endif // QT_DEBUG
        }
        mIsFirstConnection = false;

#ifndef QT_DEBUG
        checkSoftwareUpdate();
#endif

        if( mIsDisconectedPrev )
        {
            mScreenCurrent->init();
            updateStatus();
            mIsDisconectedPrev = false;
        }

    }

}

void MainWindow::updateChat()
{
    SqlResult r = gpSql->queryFast("SELECT id, text_send, sender FROM chat WHERE status=0 AND worker_id=? AND machine_id=? ORDER BY id LIMIT 1", Sql::ARGS2(mWorkerId, mMachineId));
    if( r.isError())
        return;

    if( r.rowsCount() )
    {
        gpSql->queryFast("UPDATE chat SET status=1 WHERE id=?", Sql::ARGS1(r.byName("id").toInt()) );
        QString reply = MessageBox::chat( r.byName("text_send").toString(), r.byName("sender").toString() );
        gpSql->queryFast("UPDATE chat SET status=2, text_replied=?, time_replied=current_timestamp WHERE id=?", Sql::ARGS2(reply, r.byName("id").toInt()) );
    }
}

void MainWindow::on_btnExit_clicked()
{
    if( mScreenCurrent == mScreenLogin )
        slideToScreenPrev();
    else
        slideToScreen(mScreenLogin, "Изход");
}

void MainWindow::updateStatus()
{
    if( !mClientName.isEmpty() )
        ui->status->setText( QString("    %1, %2 (%3)").arg(mMachineName).arg(mTaskName).arg(mClientName) );
    else
        ui->status->setText( QString("    %1").arg(mMachineName));
}

void MainWindow::checkSoftwareUpdate()
{
    // update software only when there is no user logged in
    if( mScreenCurrent != mScreenLogin || mIsLogged)
        return;

    int id_app = 1; // Kiosk
    int id_os = 1;  // linux forever!

    SqlResult r = gpSql->queryFast("SELECT dt FROM updates WHERE id_app=? AND id_os=?", Sql::ARGS2(id_app, id_os));
    if( r.isError())
    {
        Common::printError("Checking for updates while acessing DB for date.");
        return;
    }

    QString path = Common::getCurrentAppPath();
    QDateTime updateDT = r.byIndex(0).toDateTime();
    QFileInfo fi(path);
    QDateTime currentDT = fi.created();

    if( updateDT < currentDT )
    {
        // no new updates
        return;
    }

    MessageBox::waitShow("Обновяване на софтуера", "Моля, не изключвайте устройството от захранване или от вътрешната мрежа!");

    SqlResult rData = gpSql->queryFast("SELECT data FROM updates WHERE id_app=? AND id_os=?", Sql::ARGS2(id_app, id_os));
    if( rData.isError())
    {
        Common::printError("Downloading updates and acessing DB for date.");
        MessageBox::waitHide();
        mIsUpdatingSoftware = false;
        return;
    }

    QByteArray data = rData.byIndex(0).toByteArray();


    bool result = Common::fileWriteAll(path.append("-update"), data);

    // MessageBox::waitHide();
    mIsUpdatingSoftware = false;

    if( !result)
        Common::printError("Checking for updates while acessing DB for date.");
    else
        close();
}

bool MainWindow::event(QEvent *event){
    if (event->type() == QEvent::Gesture)
        return gestureEvent(static_cast<QGestureEvent*>(event));
    return QWidget::event(event);
}

bool MainWindow::gestureEvent(QGestureEvent *event){
    if (QGesture *swipe = event->gesture(Qt::SwipeGesture))
        swipeTriggered(static_cast<QSwipeGesture *>(swipe));
    return true;
}

void MainWindow::swipeTriggered(QSwipeGesture *)
{
}

QString gGetMachineTypeName(MachineType mt)
{
    switch(mt)
    {
    // case mtUnknown :
    case mtOffprint : return "Офсетен печат";
    case mtHotprint : return "Топъл печат";
    case mtBonding : return "";
    case mtPunching : return "";
    case mtPacking : return "";
    case mtStraight : return "";
    case mtWindows : return "";
    }

    return "Неизвестен тип машина";
}
