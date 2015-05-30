#include "formscreen.h"

FormScreen::FormScreen(QWidget *parent, QString title) :
    QWidget(parent), mTitle(title)
{
    hide();
}

FormScreen::~FormScreen()
{

}

