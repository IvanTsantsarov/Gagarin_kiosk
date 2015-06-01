#include "widgetprodoffprint.h"
#include "ui_widgetprodoffprint.h"
#include "tools.h"
#include "mainwindow.h"
#include <QPrinter>
#include <QPrinterInfo>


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
    CommonGUI::setButtonSyle(ui->btnNewPalette, fontSize + 2, true);

    CommonGUI::tableSetStyle(ui->table);
    CommonGUI::tableCreateColumns(ui->table, "КОНТРОЛНИ|ОТПЕЧАТАНИ|КОНТРОЛНО|ПЕЧАТ");
    ui->table->horizontalHeader()->hide();

    ui->webView->setContentsMargins(0, 0, 0, 0);
    ui->webView->hide();
}

WidgetProdOffprint::~WidgetProdOffprint()
{
    delete ui;
}

void WidgetProdOffprint::resizeColums()
{
    int x_end = ui->editTestSheets->pos().x() + ui->editTestSheets->width();
    int x_start = ui->editPrinted->pos().x();
    int w = ui->editTestSheets->width() + (x_start - x_end) /2;

    ui->table->setColumnWidth(0, w);
    ui->table->setColumnWidth(1, w);
    ui->table->setColumnWidth(2, w);
    ui->table->setColumnWidth(3, 32);
}


void WidgetProdOffprint::on_rowPrint()
{
    QPushButton* btnPrint = (QPushButton*)sender();
    if( !btnPrint)
        return;

    int row = btnPrint->property("row").toInt();

    QString testedStr = ui->table->item(row, 0)->text();
    QString printedStr = ui->table->item(row, 1)->text();
    QString msgStr = ui->table->item(row, 2)->text();

    print(testedStr, printedStr, msgStr);
}

void WidgetProdOffprint::addNewPalette()
{
    int countTested = QVariant(ui->editTestSheets->text()).toInt();
    int countPrinted = QVariant(ui->editPrinted->text()).toInt();
    QString controlMsg = ui->editMsg->text();

    QTableWidgetItem* item = CommonGUI::tableAddItem(ui->table, ui->editTestSheets->text(), -1, 0, false );
    CommonGUI::tableAddItem(ui->table, ui->editPrinted->text(), item->row(), 1);
    CommonGUI::tableAddItem(ui->table, ui->editMsg->text(), item->row(), 2);

    QTableWidgetItem* itemBtn = new QTableWidgetItem();
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    ui->table->setItem(item->row(), 3, itemBtn);

    QPushButton* btn = new QPushButton();

    CommonGUI::setButtonSyle(btn, 16, true);
    btn->setStyleSheet("background-image:url(:/etc/images/document_btn.png); color:white; ");
    btn->setProperty("row", item->row());
    QObject::connect(btn, SIGNAL(clicked()), this, SLOT(on_rowPrint()) );
    ui->table->setCellWidget(itemBtn->row(), 3, btn);
    ui->table->setRowHeight(item->row(), 32);

    // TODO: uncomment this to enable printing on new palette
    // print(ui->editTestSheets->text(), ui->editPrinted->text(), ui->editMsg->text());

    ui->editPrinted->clear();
    ui->editTestSheets->clear();
    ui->editTestSheets->setFocus();


}

void WidgetProdOffprint::print(QString testedStr, QString printedStr, QString msgStr)
{
    QString html = Common::fileReadAll(":/etc/print/warranty_card.html");

    html.replace("{cardid}", "Карта номер");
    html.replace("{requestid}", "Номер поръчка");
    html.replace("{client}", "Име клиент");
    html.replace("{date}", QDateTime::currentDateTime().toString());
    html.replace("{product}", "Име продукт" );
    html.replace("{assort}", "Име асортимент" );
    html.replace("{type}", "Кутии, Листове и т.н." );
    html.replace("{machine}", "Машина име" );
    html.replace("{username}", gpMainWindow->getWorkerName() );
    html.replace("{material}", "Материал име"  );
    html.replace("{controlnum}", msgStr  );
    html.replace("{printed}", printedStr  );
    html.replace("{control}", testedStr  );

    ui->webView->setHtml(html);
    // print
    QPrinterInfo pi = pi.defaultPrinter();
    QPrinter* printer = new QPrinter(pi);
    ui->webView->print(printer);
    delete printer;
}

void WidgetProdOffprint::printCard(QString testStr, QString printedStr, QString msgStr)
{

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
