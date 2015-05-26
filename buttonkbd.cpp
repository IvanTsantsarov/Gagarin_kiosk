#include "buttonkbd.h"
#include "keyboard.h"

ButtonKBD::ButtonKBD(QWidget *parent) :
    QPushButton(parent)
{
    Q_ASSERT(parent);

    connect(this, SIGNAL(clicked()), this, SLOT(onClicked()) );
}

ButtonKBD::~ButtonKBD()
{

}

void ButtonKBD::onClicked()
{
    Keyboard* kbd = (Keyboard*) parentWidget();
    kbd->buttonClicked(this);
}

