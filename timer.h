#ifndef TIMER_H
#define TIMER_H

#include <QTimer>
#include <QTime>

class QLabel;

class Timer : public QObject
{
    Q_OBJECT
    QLabel* mLabel;
    QTimer mTimer;
    QTime mTime, mElapsed;
    bool mIsTick, mIsStarted;

public:
    explicit Timer();
    void setLabel(QLabel *label);
    void stop();
    void start();
    QTime elapsed();
    ~Timer();

signals:

private slots:
    void update();
};

#endif // TIMER_H
