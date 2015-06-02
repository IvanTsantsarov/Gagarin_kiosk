#ifndef SQLTOOLS_H
#define SQLTOOLS_H

#include <QString>
#include "globals.h"

class QTableWidget;

class SqlTools
{
    Sql& mSql;
public:
    SqlTools(Sql &sql);
    ~SqlTools();

    bool log(Event e, int id_extra = 0, QString desc = "");
    static int tableFill(QTableWidget* table, QString qString, QVariantList args, int dataValuesCount);
    int production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage);
};

#endif // SQLTOOLS_H
