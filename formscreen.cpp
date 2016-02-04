#include "formscreen.h"
#include "qtimer.h"
#include "mainwindow.h"


FormScreen::FormScreen(QWidget *parent, QString title) :
    QWidget(parent), mTitle(title)
{
    hide();

    setMaximumSize( QSize(gpMainWindow->getScreenCX(), gpMainWindow->getScreenCY()));
}

FormScreen::~FormScreen()
{

}

void FormScreen::registerTable(QTableWidget *table)
{
    if( table)
        mTables.append(table);
}

void FormScreen::activateStart(int milisec)
{
    QTimer::singleShot(milisec, this, SLOT(onActivatingFinished()));
}

void FormScreen::activate()
{

}

void FormScreen::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
/*
    foreach(QTableWidget* table, mTables)
    {
        CommonGUI::tableAdjustColumns(table);
    }
*/
}

void FormScreen::onActivatingFinished()
{
    foreach(QTableWidget* table, mTables)
    {
        CommonGUI::tableAdjustColumns(table);
    }

    activatingFinished();
}

void FormScreen::activatingFinished()
{
}
