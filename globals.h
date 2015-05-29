#ifndef GLOBALS
#define GLOBALS

#define CSV_DELIMETERS_COUNT 3
#define INI_FILE_PATH ":etc/settings.ini"

#define DT_TABLEWIDGET_FORMAT "dd.MM.yyyy HH:mm"
#define DATE_TABLEWIDGET_FORMAT    "dd.MM.yyyy"
#define TIME_TABLEWIDGET_FORMAT    "HH:mm"

#define VERSION_MAJOR 1
#define VERSION_MINOR "01"

class Sql;
extern Sql* gpSql;

class SqlTools;
extern SqlTools* gpSqlTools;

enum Event
{
    // common
    eNoEvent = 0,
    eStart = 1,
    eQuit = 2,
    eCrash = 3,
    eLogin = 4,
    eLogout = 5,
    eMsg = 6,
    eTaskAssigned = 7,
    eTaskStarted = 8,
    eTaskFinished = 9,
    eTaskCancel = 10,
    eInterruptStart = 11,
    eInterruptEnd = 12,
    eMaterialIn = 13,
    eProductionOut = 14,
    eLast = 15
};

enum TaskStatus
{
    tNotAvailable = 0,
    tWaiting = 1,
    tActive = 3,
    tCancelled = 4
};

enum MachineType
{
    mUnknown = 0,
    mOffset = 1,
    tFoil = 2,
    mCut = 3,
    mSeparate = 4,
    tFold = 5
};

#endif // GLOBALS

