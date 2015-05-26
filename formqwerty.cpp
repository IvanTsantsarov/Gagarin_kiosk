#include "formqwerty.h"
#include "ui_formqwerty.h"

FormQwerty::FormQwerty() :
    ui(new Ui::FormQwerty)
{
    ui->setupUi(this);
    initButtons(ui->gridLayout);
    initButtons(ui->horizontalLayout);
}

FormQwerty::~FormQwerty()
{
    delete ui;
}
