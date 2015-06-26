#include <QProcess>
#include <QApplication>
#include "mainwindow.h"
#include "tools.h"
#include "sqltools.h"
#include "globals.h"

Sql gSql;
Sql* gpSql = &gSql;

SqlTools gSqlTools(gSql);
SqlTools* gpSqlTools = &gSqlTools;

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
    QApplication a(argc, argv);
    gpApp = &a;
    Q_INIT_RESOURCE(resources);

    MainWindow w;
    w.show();

    return a.exec();
}
