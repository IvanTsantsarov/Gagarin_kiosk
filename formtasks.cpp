#include "formtasks.h"
#include "ui_formtasks.h"

FormTasks::FormTasks(QWidget *parent) :
    FormScreen(parent),
    ui(new Ui::FormTasks)
{
    ui->setupUi(this);
}

FormTasks::~FormTasks()
{
    delete ui;
}

void FormTasks::activate()
{

}

void FormTasks::deactivate()
{

}

void FormTasks::clear()
{

}
