#include <QDebug>
#include <QTime>
#include <QDate>
#include <QDir>
#include <QProcess>
#ifdef GUI
    #include <QFileDialog>
    #include <QMainWindow>
#endif

#include <math.h>


#include "common.h"

#ifdef GLOBALS_INCLUDE
    #include "globals.h"
#endif

#ifdef __linux__
    #define NEW_LINE "\n"
#else
    #define NEW_LINE "\r\n"
#endif

Common g_common;


Common::Common()
{
    m_log.setFileName(LOG_FILE);
    m_log.open(QIODevice::WriteOnly);
}

Common::~Common()
{
    m_log.close();
}

bool Common::m_isPrinting = false;

void Common::print(const QString& str, bool isTimestamp)
{
    if( Common::m_isPrinting )
        return;

    Common::m_isPrinting = true;

    if( !isTimestamp )
        qDebug() << str;

    QString timeStamp = QTime::currentTime().toString("[HH:mm:ss:zzz]");
    QString dateStamp = QDate::currentDate().toString("[dd.MM.yyyy]");
    QString all = QString("%1%2%3\n").arg(dateStamp).arg(timeStamp).arg(str);

    if( isTimestamp )
        qDebug() << all;

    m_log.write(all.toLocal8Bit());
    m_log.flush();

    Common::m_isPrinting = false;
}

void Common::printEmpty(const QString& str)
{
    g_common.print(str);
}

void Common::printInfo(const QString& infoString, bool isTimestamp)
{
    QString str( QString(">%1").arg(infoString));
    g_common.print(str, isTimestamp);
}

void Common::printWarning(const QString& warningString, bool isTimestamp)
{
    QString str( QString("Warning:%1").arg(warningString));
    g_common.print(str, isTimestamp);
}

void Common::printError(const QString &errorString, bool isTimestamp)
{
    QString str( QString("Error:%1").arg(errorString) );
    g_common.print(str, isTimestamp);
}

QString Common::formatFloat(float value)
{
    return QString("%L1").arg(value, 0, 'f', 2, '0');
}

QString Common::formatInt(int value)
{
    return QString("%L1").arg(value);
}

QString Common::formatValue(float value)
{
    if( (value - (int)value) < 0.0000001f )
        return formatInt((int)value);

    return formatFloat(value);
}

QString Common::formatQVariant(QVariant value)
{
    QString result;
    QVariant::Type type = value.type();
    switch(type)
    {
    case QMetaType::Float:
    case QVariant::Double:
        result = Common::formatValue(value.toFloat());
        break;
    case QVariant::Int:
    case QVariant::UInt:
    case QVariant::ULongLong :
        result = Common::formatInt(value.toInt());
        break;
#ifdef GLOBALS_INCLUDE
    case QVariant::Date:
        result = value.toDate().toString(DATE_TABLEWIDGET_FORMAT);
        break;
    case QVariant::Time:
        result = value.toDate().toString(TIME_TABLEWIDGET_FORMAT);
        break;

    case QVariant::DateTime:
        result = value.toDate().toString(DT_TABLEWIDGET_FORMAT);
        break;
#endif // #ifdef GLOBALS_INCLUDE
    default:
        result = value.toString();
    }

    return result;
}

#ifdef GUI
// returns empty string if nothing is selected
QString Common::askForDir(QString dirStr, QString title, QStandardPaths::StandardLocation dirType)
{
    if( dirStr.isEmpty() )
        dirStr = QStandardPaths::displayName(dirType);

    QFileDialog dialog;
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setOption(QFileDialog::ShowDirsOnly);
    dialog.setDirectory(dirStr);

    dialog.setLabelText(QFileDialog::Accept, "Избери" );
    dialog.setLabelText(QFileDialog::Reject, "Отказ" );
    dialog.setWindowTitle(title);
    dialog.setLabelText(QFileDialog::FileName, "Име на файла:");

    if( !dialog.exec() )
        return QString();

    QStringList ls = dialog.selectedFiles();
    if( ls.count() < 1 )
        return QString();

    return ls.first();
}

// returns empty string if nothing is selected
// fileNameFilter is in form "*.exe;*.bin..."
QString Common::askForPath(QString dirStr, QString fileNameFilter, QString title, QString fileName)
{
    if( dirStr.isEmpty() )
        dirStr = QStandardPaths::displayName(QStandardPaths::DocumentsLocation) + QDir::separator();

    QDir dir(dirStr);
    if( !dir.exists())
        return QString();

    QFileDialog dialog;
    dialog.setFileMode(QFileDialog::AnyFile);
    dialog.setNameFilter(fileNameFilter);
    dialog.setDirectory(dirStr);
    dialog.setLabelText(QFileDialog::FileName, "Име на файла:");
    dialog.setLabelText(QFileDialog::Accept, "Избери" );
    dialog.setLabelText(QFileDialog::Reject, "Отказ" );
    dialog.setWindowTitle(title);

    // dialog.setLabelText(QFileDialog::LookIn,  );


    if( !dialog.exec() )
        return QString();

    QStringList ls = dialog.selectedFiles();
    if( ls.count() < 1 )
        return QString();

    return ls.first();
}
#endif // #ifdef GUI

QString Common::chooseUniqueFileName(QDir dir, QString base, QString extension)
{
    if( !dir.exists())
        return QString();

    int index = 0;
    QString name;
    bool isExist = false;

    do
    {
        name = QString("%1%2.%3").arg(base).arg(index++).arg(extension);
        QString path = dir.absoluteFilePath(name);
        QFileInfo fi(path);
        isExist = fi.exists();
    }while(isExist);

    return name;
}


#ifdef PAINTER
int Common::drawText(QPainter *painter, const QPointF offset, const int width, QString str, int border)
{
    if( !painter)
        return -1;

    QFontMetrics fm(painter->font());

    // draw line
    if( fm.width(str) <= width )
    {
        painter->drawText(offset, str );
        return fm.height();
    }

    // draw multiline
    int strLen = str.length();
    int lastSpace = -1;
    bool isWidthEnd = false;
    QString strDraw = str;
    int offsetY = offset.y();

    for( int i = 0; i < strLen; i ++)
    {
        if( strDraw[i].isSpace() )
            lastSpace = i;


        if( !isWidthEnd )
        {
            QString strCut = strDraw.left(i);
            if( fm.width(strCut) > width )
                isWidthEnd = true;
        }

        if( isWidthEnd && lastSpace >= 0)
        {
            painter->drawText(QPointF(offset.x(), offsetY), strDraw.left(lastSpace).trimmed());
            offsetY += fm.height() + border;

            strLen -= lastSpace;
            strDraw = str.right(strLen);
            i = 0;
            lastSpace = -1;

        }
    }

    painter->drawText(QPointF(offset.x(), offsetY), strDraw.trimmed() );
    offsetY += fm.height() + border;

    return offsetY - offset.y();
}

void Common::addVertionToTitle(QMainWindow *mainWindow)
{
    if( !mainWindow)
    {
        Common::printError("Common::addVertionToTitle(): mainWindow is NULL");
        return;
    }

    QString title = mainWindow->windowTitle();
    title = QString("%1 (версия %2.%3)").arg(title).arg(HERTI_VERSION_MAJOR).arg(HERTI_VERSION_MINOR);
    mainWindow->setWindowTitle(title);
}

#endif // #ifdef PAINTER
