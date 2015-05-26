#ifndef COMMONGUI_H
#define COMMONGUI_H

#include <QVariantList>
#include <QColor>
#include <QSize>
#include <QSqlQuery>


#define VERTICAL_HEADER_FLAG '*'

// TODO: uncomment this row  and comment next row for
#define VERTICAL_HEADER_FLAG_STRING QString(VERTICAL_HEADER_FLAG)
//#define VERTICAL_HEADER_FLAG_STRING QString("")


class QTableWidget;
class QTableWidgetItem;
class QPushButton;


struct RowStructItem
{
    QVariant item;
    bool isFormat;
};

struct RowStruct
{
    QList<RowStructItem> items;
    QVariantList data;
    bool isColor;
    QColor color;
    RowStruct()
    {
        isColor = false;
    }

    void appendItem(QVariant item, bool isFormat = false)
    {
        RowStructItem rsi;
        rsi.item = item;
        rsi.isFormat = isFormat;
        items.append(rsi);
    }
};


class CommonGUI
{
public:
    CommonGUI();
    ~CommonGUI();

    static int tableFill(QTableWidget* table, QSqlQuery& q, QList<bool>* verticalHeaderMarks = NULL);
    static int tableFill(QTableWidget* table, QList<RowStruct> &ls, QList<bool> *verticalHeaderMarks = NULL);
    static void tableClear(QTableWidget *table);
    static void tableUpdateRowFlag(QTableWidget* table, int dataColIndex);
    static bool tableSetItemData(QTableWidgetItem* item, QVariant value);
    static QVariant tableGetItemData(QTableWidgetItem* item);
    static void tableSetRowColor(QTableWidget *table, int row = 0, QColor color = QColor("#FFFFFF"));
    static QTableWidgetItem *tableAddItem(QTableWidget* table, QString text, int row, int col, int insertRow = -1, bool isFlags = true);
    static bool setButtonSyle(QPushButton* btn, int fontSize = 16, bool isStyleSheet = true, bool isSize = false, QSize size = QSize(0,0));
    static bool setTransparentSyle(QWidget* w);
    static bool setFont(QWidget* w, int pointSize = 16, bool isBold = false);
};

#endif // COMMONGUI_H
