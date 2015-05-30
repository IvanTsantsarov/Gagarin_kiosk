#include <QDateTime>
#include <QTableWidget>
#include "sqltools.h"
#include "mainwindow.h"
#include "tools.h"

SqlTools::SqlTools(Sql &sql) :
    mSql(sql)
{

}

SqlTools::~SqlTools()
{

}

bool SqlTools::log(Event e, int id_extra, QString desc)
{
    if( !gpSql || !gpMainWindow)
        return false;

   SqlResult r = mSql.queryFast("INSERT INTO log(id_event, id_worker, id_machine, id_extra, dt, \"desc\") VALUES( ?, ?, ?, ?, ?, ?)",
                                  Sql::ARGS6(e, gpMainWindow->getWorkerId(), gpMainWindow->getMachineId(), id_extra, QDateTime::currentDateTime(),desc) );
   return !r.isError();
}

int SqlTools::tableFill(QTableWidget *table, QString strQuery, QVariantList args, int dataValuesCount)
{
    QSqlQuery q = gpSql->query(strQuery, args, true);
    return CommonGUI::tableFill(table, q, dataValuesCount);
}

