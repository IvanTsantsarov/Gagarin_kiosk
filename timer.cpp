#include "timer.h"

#include <QLabel>


Timer::Timer()
{
    mLabel = NULL;
    mIsTick = true;
    mIsStarted = false;
}

void Timer::setLabel(QLabel *label)
{
    if(mLabel && !label)
        QObject::disconnect(&mTimer, SIGNAL(timeout()), this, SLOT(update()));

    if(!mLabel && label)
    {
        QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(update()));
        label->setAlignment(Qt::AlignRight | Qt::AlignBottom);
        mTimer.start(1000);
    }

    mLabel = label;
}

void Timer::stop()
{
    mIsStarted = false;
    if( mLabel )
        mLabel->setText("");
}

void Timer::start()
{
    mIsTick = true;
    mIsStarted = true;
    mTime.start();
    mTime.restart();
}

QTime Timer::elapsed()
{
    int s = mTime.elapsed() / 1000;
    int h = s / (60 * 60);
    int m = (s - h*60) / 60;
    s = (s - h*60 - m*60);

    return QTime (h, m, s);
}

Timer::~Timer()
{

}

void Timer::update()
{
    if(!mIsStarted || !mLabel)
        return;

    QTime t = elapsed();

    QString txt;

    if( t.hour() > 0)
        txt.append( t.toString( QString("h:mm%1ss ч  ").arg(mIsTick ? ':' : '.')) );
    else
    {
        if( t.minute() > 0)
            txt.append( t.toString( QString("m%1ss мин  ").arg(mIsTick ? ':' : '.')) );
        else
            txt.append( t.toString( "s сек  ") );
    }

    mLabel->setText(txt);
}

