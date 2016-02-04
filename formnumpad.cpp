#include "formnumpad.h"
#include "tools.h"
#include "ui_formnumpad.h"

FormNumpad::FormNumpad() :
    ui(new Ui::FormNumpad)
{
    ui->setupUi(this);
    initButtons(ui->gridLayout);
    QSize s( ui->btn_0->minimumWidth() * 3, ui->btn_0->minimumHeight() * 4);
    setMinimumSize(s);
    setMaximumSize(s);
}

FormNumpad::~FormNumpad()
{
    delete ui;
}


