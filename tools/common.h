#ifndef COMMON_H
#define COMMON_H

#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QStandardPaths>

#ifdef PAINTER
#include <QPainter>
#endif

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
#ifdef GUI
    static QString askForDir(QString dirStr, QString title = "Моля, изберете директория", QStandardPaths::StandardLocation dirType = QStandardPaths::DocumentsLocation);
    static QString askForPath(QString dirStr = "", QString fileNameFilter = "*.*", QString title = "Изберете име на файл", QString fileName = "");
#endif
    static QString chooseUniqueFileName(QDir dir, QString base = "noname", QString extension = "txt");

#ifdef PAINTER
    static int drawText(QPainter *painter, const QPointF offset, const int width, QString str, int border = 0);
#endif

    static void addVertionToTitle(QMainWindow* mainWindow);


};

#endif
