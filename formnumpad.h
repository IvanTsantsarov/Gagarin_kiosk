#ifndef FORMNUMPAD_H
#define FORMNUMPAD_H

#include "keyboard.h"

namespace Ui {
class FormNumpad;
}

class FormNumpad : public Keyboard
{
    Q_OBJECT

public:
    explicit FormNumpad();
    ~FormNumpad();

private:
    Ui::FormNumpad *ui;
};

#endif // FORMNUMPAD_H
