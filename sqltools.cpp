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
                                  Sql::ARGS6(e, gpMainWindow->getWorkerId(), gpMainWindow->getMachineId(), id_extra, QDateTime::currentDateTime(),desc), false );
   return !r.isError();
}

int SqlTools::production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage)
{
    if( !gpSql || !gpMainWindow)
        return false;

    QVariantList vs;
    SqlResult r = mSql.queryFast("INSERT INTO production(dt, id_task, id_worker, summary, circulacion, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrl_msg) VALUES( now(), ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?) RETURNING id",
                                  Sql::ARGS11( gpMainWindow->getTaskId(), gpMainWindow->getMachineId(), isSummary, circulation, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrlMessage ) );

   if( r.isError() )
       return -1;

   return r.byIndex(0).toInt();
}


int SqlTools::tableFill(QTableWidget *table, QString strQuery, QVariantList args, int dataValuesCount)
{
    QSqlQuery q = gpSql->query(strQuery, args, true);
    return CommonGUI::tableFill(table, q, dataValuesCount);
}

