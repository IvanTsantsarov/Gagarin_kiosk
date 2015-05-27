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

enum Event
{
    // common
    eNoEvent = 0,
    eLogin = 1,
    eLogout = 2,
    eTaskAssigned = 3,
    eTaskStarted = 4,
    eTaskFinished = 5,
    eTaskCancel = 6,
    eInterruptStart = 7,
    eInterruptEnd = 8,
    eMaterialIn = 9,
    eProductionOut = 10,
    eLast = 11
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

