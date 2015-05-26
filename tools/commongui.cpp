#include "commongui.h"
#include "common.h"
#include <QTableWidgetItem>
#include <QPushButton>
#include <QFontDatabase>

CommonGUI::CommonGUI()
{

}

CommonGUI::~CommonGUI()
{

}

int CommonGUI::tableFill(QTableWidget* table, QSqlQuery& q, QList<bool>* verticalHeaderMarks)
{
    QList<RowStruct> ls;

    do
    {
        RowStruct rs;
        for( int col = 0; col < table->columnCount(); col ++ )
            rs.appendItem(q.value(col));

        ls.append(rs);
    }while(q.next());

    return CommonGUI::tableFill(table, ls, verticalHeaderMarks);
}

int CommonGUI::tableFill(QTableWidget* table, QList<RowStruct>& ls, QList<bool>* verticalHeaderMarks)
{
    int rowsCount = ls.count();

    table->clearContents();
    table->setRowCount(rowsCount);

    int colsCount = table->columnCount();
    int colsCountMax = 0;

    for( int row = 0; row < rowsCount; row ++)
    {
        RowStruct rs = ls.at(row);
        int colsCountWithText = 0;
        for( int i = 0; i < rs.items.count(); i ++)
        {
            if( !rs.items.at(i).item.toString().isEmpty() )
                colsCountWithText = i+1;
        }

        if( colsCountMax < colsCountWithText)
            colsCountMax = colsCountWithText;

        // put mark on vertical header item
        if(verticalHeaderMarks )
        {
            QTableWidgetItem * rowItem = table->verticalHeaderItem(row);
            if( rowItem)
                delete rowItem;

            bool isProcessed = verticalHeaderMarks->at(row);
            rowItem = new QTableWidgetItem(QString("%1 %2").arg(row+1).arg(isProcessed? VERTICAL_HEADER_FLAG_STRING : ""));
            table->setVerticalHeaderItem(row, rowItem);
        }


        // fill text and data
        int colsCountData = rs.data.count() < colsCount ? rs.data.count() : colsCount;
        for( int col = 0; col < colsCountMax; col ++)
        {
            const RowStructItem& rowStructItem = rs.items.at(col);
            QString itemText = rowStructItem.isFormat ? Common::formatQVariant(rowStructItem.item) : rowStructItem.item.toString();
            QTableWidgetItem* item = table->item(row, col);
            if( item)
                delete item;
            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            item->setText(itemText);
            table->setItem(row, col, item);

            if( col < colsCountData)
                tableSetItemData(item, rs.data.at(col));
        }

        if( rs.isColor )
            tableSetRowColor(table, row, rs.color );
    }

    table->resizeColumnsToContents();

    return colsCountMax;
}

void CommonGUI::tableClear(QTableWidget *table)
{
    if( table == NULL )
        return;
    table->clearContents();
    table->setRowCount(0);
}

bool CommonGUI::tableSetItemData(QTableWidgetItem *item, QVariant value)
{
    if( !item) return false;
    item->setData(Qt::UserRole, value);
    return true;
}

QVariant CommonGUI::tableGetItemData(QTableWidgetItem *item)
{
    if( !item) return QVariant();
    return item->data(Qt::UserRole);
}

void CommonGUI::tableSetRowColor(QTableWidget *table, int row, QColor color)
{
    int colsCount = table->columnCount();
    for( int col = 0; col < colsCount; col ++ )
    {
        QTableWidgetItem* item = table->item(row, col);
        if( item )
            item->setBackgroundColor(color);
    }
}

QTableWidgetItem* CommonGUI::tableAddItem(QTableWidget *table, QString text, int row, int col, int insertRow, bool isFlags)
{
    switch(insertRow)
    {
       case 0: table->insertRow(0); row = 0; break;
       case 1: table->insertRow(table->rowCount()); row = table->rowCount();break;
    }

    QTableWidgetItem* item = new QTableWidgetItem();
    if( isFlags )
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);

    item->setText(text);
    table->setItem(row, col, item);

    return item;
}

bool CommonGUI::setButtonSyle(QPushButton *btn, int fontSize, bool isStyleSheet, bool isSize, QSize size)
{
    if( !btn)
        return false;

    btn->setFlat(true);
    btn->setFocusPolicy(Qt::NoFocus);
    if( isStyleSheet)
        btn->setStyleSheet("background-image: url(:/etc/images/btn.png); color: #FFFFFF");

    if( !size.width() )
        size.setWidth(148);

    if( !size.height() )
        size.setHeight(46);

    if( isSize)
    {
        btn->setMinimumWidth(size.width());
        btn->setMaximumWidth(size.width());
        btn->setMinimumHeight(size.height());
        btn->setMaximumHeight(size.height());
    }

    CommonGUI::setFont(btn, fontSize);

    return true;
}

bool CommonGUI::setTransparentSyle(QWidget *w)
{
    if( !w)
        return false;
    w->setStyleSheet("background-image: url(:/etc/images/none.png);");

    return true;
}

bool CommonGUI::setFont(QWidget *w, int pointSize, bool isBold)
{
    if( !w)
        return false;

    QFontDatabase gFDB;
    QFont f = gFDB.font( "Kelson Sans BG", isBold ? "Regular" : "Light", pointSize );
    w->setFont(f);
    return true;
}

void CommonGUI::tableUpdateRowFlag(QTableWidget* table, int dataColIndex)
{
    if( !table || !table->verticalHeader())
        return;

    if( dataColIndex < 0 || dataColIndex >= table->columnCount())
    {
        Common::printError( QString("MainWindowWarehouse::updateTableVerticalHeaderFlag(..): Invalid dataColIndex (%1)").arg(dataColIndex) );
        return;
    }

    for( int row = 0; row < table->rowCount(); row ++ )
    {
        QTableWidgetItem* item = table->item(row, dataColIndex);
        Q_ASSERT(item);
        bool isFlag = tableGetItemData(item).toBool();
        QTableWidgetItem* headerItem = table->verticalHeaderItem(row);
        if( headerItem)
            headerItem->setText(QString("%1 %2").arg(row+1).arg(isFlag ? VERTICAL_HEADER_FLAG_STRING : ""));
    }
}
