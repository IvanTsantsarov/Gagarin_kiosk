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
    QString mTitle;
public:
    explicit FormScreen(QWidget *parent, QString title);
    ~FormScreen();

    QString getTitle(){ return mTitle; }

    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void clear() = 0;
signals:

public slots:
};

#endif // FORMSCREEN_H
