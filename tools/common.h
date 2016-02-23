#ifndef COMMON_H
#define COMMON_H

#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QString>
#include <QStringList>
#include <QDateTime>

#define LOG_FILE "log.txt"

class QMainWindow;

class Common
{
    QFile m_log;
    static bool m_isPrinting;

    void print(const QString& str, bool isTimestamp = false);
public:
    Common();
    ~Common();

    static bool restartApplication();
    static void processSystemEvents(int itterations = 20);

    static void printEmpty(const QString& str);

    static void printInfo(const QString& infoString, bool isTimestamp=false);
    static void printInfo(const char* infoString, bool isTimestamp=false){ printInfo(QString::fromLatin1(infoString), isTimestamp); }

    static void printWarning(const QString& warningString, bool isTimestamp=false);
    static void printWarning(const char* infoString, bool isTimestamp=false){ printWarning(QString::fromLatin1(infoString), isTimestamp); }

    static void printError(const QString& errorString, bool isTimestamp=false);
    static void printError(const char* errorString, bool isTimestamp=false){ printError(QString::fromLatin1(errorString), isTimestamp); }
    static QString formatFloat(float value);
    static QString formatInt(int value);
    static QString formatValue(float value);
    static QString formatQVariant(QVariant value);
    static QString chooseUniqueFileName(QDir dir, QString base = "noname", QString extension = "txt");
    static QString getVersionString();
    static QString fileReadAll(QString path);
    static bool fileWriteAll(QString path, QByteArray data);
    static QString getCurrentAppPath();

    static void setDateTimeFormat(QString format);
    static void setDateFormat(QString format);
    static void setTimeFormat(QString format);

    static QString getCurrentIP(QString *mac = NULL);
    static int randInt(int minValue, int maxValue);
};

#endif
