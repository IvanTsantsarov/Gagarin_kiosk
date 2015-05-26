#ifndef FORMQWERTY_H
#define FORMQWERTY_H

#include "keyboard.h"

namespace Ui {
class FormQwerty;
}

class FormQwerty : public Keyboard
{
    Q_OBJECT

public:
    explicit FormQwerty();
    ~FormQwerty();

private:
    Ui::FormQwerty *ui;
};

#endif // FORMQWERTY_H
