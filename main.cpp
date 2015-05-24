#include "mainwindow.h"
#include <QApplication>
#include "tools.h"
#include "globals.h"

Sql gSql;
Sql* gpSql = NULL;

int main(int argc, char *argv[])
{
    gpSql = &gSql;

    QApplication a(argc, argv);
    Q_INIT_RESOURCE(resources);

    MainWindow w;
    w.show();

    return a.exec();
}
