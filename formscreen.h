#ifndef FORMSCREEN_H
#define FORMSCREEN_H

#include <QWidget>

#include "tools.h"
#include "globals.h"
#include "messagebox.h"
#include "sqltools.h"
#include "mainwindow.h"


class FormScreen : public QWidget
{
    Q_OBJECT

    friend class MainWindow;

    QString mTitle;
    QList<QTableWidget*> mTables;

public:
    explicit FormScreen(QWidget *parent, QString title);
    ~FormScreen();

    QString getTitle(){ return mTitle; }

    void registerTable(QTableWidget* table);

    virtual void init() = 0;
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void clear() = 0;
    virtual void activatingFinished() = 0;

protected:
    void activateStart(int milisec);
    virtual void resizeEvent(QResizeEvent *event);
signals:

protected slots:
    void onActivatingFinished();
};

#endif // FORMSCREEN_H
