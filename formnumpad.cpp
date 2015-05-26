#include "formnumpad.h"
#include "tools.h"
#include "ui_formnumpad.h"

FormNumpad::FormNumpad() :
    ui(new Ui::FormNumpad)
{
    ui->setupUi(this);
    initButtons(ui->gridLayout);
}

FormNumpad::~FormNumpad()
{
    delete ui;
}


