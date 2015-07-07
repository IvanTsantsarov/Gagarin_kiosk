#include <QProcess>
#include <QApplication>
#include "mainwindow.h"
#include "tools.h"
#include "sqltools.h"
#include "globals.h"
#include "crash_linux.h"


Sql* gpSql = NULL;
SqlTools* gpSqlTools = NULL;

QApplication* gpApp = NULL;

bool Common::restartApplication()
{
    if( !gpApp) return false;
    gpApp->quit();
    return QProcess::startDetached(gpApp->arguments()[0], gpApp->arguments());
}

void Common::processSystemEvents(int itterations)
{
    for( int i = 0; i < itterations; i ++)
        QCoreApplication::processEvents();
}

int main(int argc, char *argv[])
{
    Sql gSql;
    gpSql = &gSql;

    SqlTools gSqlTools(gSql);
    gpSqlTools = &gSqlTools;

    //crashCatch();

    QApplication a(argc, argv);
    gpApp = &a;
    Q_INIT_RESOURCE(resources);

    MainWindow w;
    w.show();

    return a.exec();
}
