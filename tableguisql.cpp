#include "tableguisql.h"

#include <QSqlRelationalTableModel>
#include  <QTableWidget>
#include "tools.h";


TableGuiSql::TableGuiSql(QTableWidget *table, Sql *sql)
{
    mModel = NULL;

}

TableGuiSql::~TableGuiSql()
{

}

