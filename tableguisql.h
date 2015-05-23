#ifndef TABLEGUISQL_H
#define TABLEGUISQL_H

#include <QObject>

class QSqlRelationalTableModel;
class QTableWidget;
class Sql;

class TableGuiSql
{
    QSqlRelationalTableModel* mModel;
    Sql* mSql;
public:
    TableGuiSql(QTableWidget* table, Sql* sql);
    ~TableGuiSql();

};

#endif // TABLEGUISQL_H
