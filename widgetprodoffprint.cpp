#include "widgetprodoffprint.h"
#include "ui_widgetprodoffprint.h"
#include "tools.h"
#include "mainwindow.h"
#include <QPrinter>


WidgetProdOffprint::WidgetProdOffprint(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetProdOffprint)
{
    ui->setupUi(this);

    int fontSize = 22;
    CommonGUI::setFont(ui->labelTestSheets, fontSize);
    CommonGUI::setFont(ui->labelPrinted, fontSize);
    CommonGUI::setFont(ui->labelMsg, fontSize);

    CommonGUI::setFont(ui->editTestSheets, fontSize);
    CommonGUI::setFont(ui->editPrinted, fontSize);
    CommonGUI::setFont(ui->editMsg, fontSize);

    CommonGUI::setFont(ui->labelStatistics, 18);
    CommonGUI::setButtonSyle(ui->btnNewPalette, fontSize + 2);

    CommonGUI::tableSetStyle(ui->table);
    CommonGUI::tableCreateColumns(ui->table, "КОНТРОЛНИ|ОТПЕЧАТАНИ|КОНТРОЛНО");
    ui->table->horizontalHeader()->hide();
}

WidgetProdOffprint::~WidgetProdOffprint()
{
    delete ui;
}

void WidgetProdOffprint::addNewPalette()
{
    int countTested = QVariant(ui->editTestSheets->text()).toInt();
    int countPrinted = QVariant(ui->editPrinted->text()).toInt();
    QString controlMsg = ui->editMsg->text();

    QTableWidgetItem* item = CommonGUI::tableAddItem(ui->table, ui->editTestSheets->text(), -1, 0, 0, false );
    CommonGUI::tableAddItem(ui->table, ui->editPrinted->text(), item->row(), 1);
    CommonGUI::tableAddItem(ui->table, ui->editMsg->text(), item->row(), 2);

    ui->editPrinted->clear();
    ui->editTestSheets->clear();
    ui->editTestSheets->setFocus();

    QString html = Common::fileReadAll(":/etc/print/warranty_card.html");
    ui->webView->setHtml(html);
    // QPrinter printer;

    // ui->webView->print(printer);

}


void WidgetProdOffprint::on_btnNewPalette_clicked()
{
    addNewPalette();
}

void WidgetProdOffprint::on_editTestSheets_returnPressed()
{
    gpMainWindow->getNumpad().setLineEdit(ui->editPrinted);
}

void WidgetProdOffprint::on_editPrinted_returnPressed()
{
    gpMainWindow->getNumpad().setLineEdit(ui->editMsg);
}

void WidgetProdOffprint::on_editMsg_returnPressed()
{

}
