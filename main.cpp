#include "mainwindow.h"
#include <QApplication>
#include "tools.h"
#include "sqltools.h"
#include "globals.h"

Sql gSql;
Sql* gpSql = &gSql;

SqlTools gSqlTools(gSql);
SqlTools* gpSqlTools = &gSqlTools;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Q_INIT_RESOURCE(resources);

    MainWindow w;
    w.show();

    return a.exec();
}
