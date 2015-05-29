#ifndef FORMSCREEN_H
#define FORMSCREEN_H

#include <QWidget>

class FormScreen : public QWidget
{
    Q_OBJECT
public:
    explicit FormScreen(QWidget *parent = 0);
    ~FormScreen();

    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void clear() = 0;
signals:

public slots:
};

#endif // FORMSCREEN_H
