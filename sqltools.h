#ifndef SQLTOOLS_H
#define SQLTOOLS_H

#include <QString>
#include "globals.h"

class SqlTools
{
    Sql& mSql;
public:
    SqlTools(Sql &sql);
    ~SqlTools();

    bool log(Event e, int id_extra = 0, QString desc = "");
};

#endif // SQLTOOLS_H
