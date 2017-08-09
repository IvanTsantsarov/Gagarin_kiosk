#include "widgetproduction.h"
#include "ui_widgetproduction.h"
#include "tools.h"
#include "mainwindow.h"
#include "messagebox.h"
#include "formproduction.h"
#include <QPrinter>
#include <QPrinterInfo>


WidgetProduction::WidgetProduction(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetProduction)
{
    ui->setupUi(this);

    mPalettesCount = 0;

    int fontSize = 22;
    CommonGUI::setFont(ui->labelTestSheets, fontSize);
    CommonGUI::setFont(ui->labelPrinted, fontSize);
    CommonGUI::setFont(ui->labelMsg, fontSize);

    CommonGUI::setFont(ui->editTestSheets, fontSize);
    CommonGUI::setFont(ui->editPrinted, fontSize);
    CommonGUI::setFont(ui->editMsg, fontSize);

    CommonGUI::setFont(ui->labelStatistics, 18);
    CommonGUI::setButtonSyle(ui->btnNewPalette, fontSize, true);

    CommonGUI::setFont(ui->labelVerticalHeader, 18);

    CommonGUI::tableSetStyle(ui->table);

    ui->table->horizontalHeader()->hide();

	// TODO: webview replace with
	// http://doc.qt.io/qt-5/qtwebenginewidgets-qtwebkitportingguide.html
	// ui->webView->setContentsMargins(0, 0, 0, 0);
	// QObject::connect( ui->webView, SIGNAL(loadFinished(bool)), this, SLOT(onPrintPageLoaded(bool)));
	// ui->webView->hide();
}

WidgetProduction::~WidgetProduction()
{
    delete ui;
}

void WidgetProduction::init()
{
    if( !gpMainWindow->hasPrevOperation())
        CommonGUI::tableCreateColumns(ui->table, "БРОЙ|КОНТРОЛНИ|ОТПЕЧАТАНИ|КОНТРОЛНО|ВРЕМЕ|КАРТА");
    else
        CommonGUI::tableCreateColumns(ui->table, "БРОЙ|КОНТРОЛНИ|ОТПЕЧАТАНИ|КОНТРОЛНО|ВРЕМЕ");

}

void WidgetProduction::resizeColums()
{
    int w = ui->editTestSheets->width();

    int wl = ui->labelVerticalHeader->width();
    ui->table->setColumnWidth(0, wl);
    ui->table->setColumnWidth(1, w);
    ui->table->setColumnWidth(2, w);
    ui->table->setColumnWidth(3, w);
    ui->table->setColumnWidth(4, w/2 + 20);
    ui->table->setColumnWidth(5, ui->table->width() - wl - w/4 - 3*w - w/2 - 20);
    ui->labelVerticalHeader->resize( w/4, ui->labelVerticalHeader->height());
}


void WidgetProduction::on_rowPrint()
{
    QPushButton* btnPrint = (QPushButton*)sender();
    if( !btnPrint)
        return;

    int id_production = btnPrint->property("id_production").toInt();
    print(id_production);
}

void WidgetProduction::addNewPalette()
{
    mPalettesCount ++;

    int countTested = QVariant(ui->editTestSheets->text()).toInt();
    ui->editTestSheets->setText(QVariant(countTested).toString());

    int countPrinted = QVariant(ui->editPrinted->text()).toInt();
    ui->editPrinted->setText(QVariant(countPrinted).toString());

    int controlMsg = QVariant(ui->editMsg->text()).toInt();
    ui->editMsg->setText(QVariant(controlMsg).toString());

    QDateTime dt = QDateTime::currentDateTime();

    // insert new record in DB
    int id_production = gpSqlTools->production(false, 0, 0, 0, 0, countTested, 0, countPrinted, controlMsg);
    if( id_production < 0)
    {
        MessageBox::error("Грешка при добавянето!", "Може да е вследствие липса на връзка със сървъра. Моля, опитайте отново след малко или потърсете помощ от администратора...");
        return;
    }

    int alignment = Qt::AlignBottom|Qt::AlignRight;
    QTableWidgetItem* item = CommonGUI::tableAddItem(ui->table, QVariant(mPalettesCount).toString(), 0, 0, true );
    ui->table->setRowHeight(item->row(), 32);
    item->setTextAlignment(alignment);
    CommonGUI::tableAddItem(ui->table, ui->editTestSheets->text(), item->row(), 1)->setTextAlignment(alignment);
    CommonGUI::tableAddItem(ui->table, ui->editPrinted->text(), item->row(), 2)->setTextAlignment(alignment);
    CommonGUI::tableAddItem(ui->table, ui->editMsg->text(), item->row(), 3)->setTextAlignment(alignment);
    CommonGUI::tableAddItem(ui->table, dt.toString("hh:mm:ss"), item->row(), 4)->setTextAlignment(Qt::AlignBottom|Qt::AlignHCenter);

    QTableWidgetItem* itemBtn = CommonGUI::tableAddItem(ui->table, "", item->row(), 5);
    itemBtn->setTextAlignment(Qt::AlignBottom|Qt::AlignHCenter);

    if( !gpMainWindow->hasPrevOperation())
    {
        QPushButton* btn = new QPushButton();
        CommonGUI::setButtonSyle(btn, 16, true);
        btn->setMinimumHeight(0);
        btn->setStyleSheet("background:url(':/etc/images/document_btn.png') no-repeat center center; color:white; ");
        QObject::connect(btn, SIGNAL(clicked()), this, SLOT(on_rowPrint()) );
        ui->table->setCellWidget(item->row(), 5, btn);

        btn->setProperty("id_production", id_production);
    }

    // TODO: uncomment this to enable printing on new palette
    if( !gpMainWindow->hasPrevOperation() )
        print(id_production);

    ui->editPrinted->clear();
    ui->editTestSheets->clear();

    ui->editTestSheets->showKeyboard();

    updateStatus();
}

void WidgetProduction::updateStatus()
{
    if( gpMainWindow->getTaskId() < 0 )
    {
        clear();
        return;
    }

    SqlResult r = gpSql->queryFast("SELECT quantity,remains FROM task WHERE id = ?", Sql::ARGS1(gpMainWindow->getTaskId()));

    int quantity = r.byName("quantity").toInt();
    int remains = r.byName("remains").toInt();
    int printed = quantity - remains;
    QString str = QString("Тираж:\n%1\nИзработени:\n%2\nОстават:\n%3\n").arg(quantity).arg(printed).arg(remains);

    ((FormProduction*)parent())->setStatus(str);

    if( remains < 1)
    {
        if( MessageBox::question("Тиража приключен?", "Вие приключихте целият тираж. Желаете ли да преминете към следваща задача?") )
        {
            gpMainWindow->taskFinish();
        }
    }
}

void WidgetProduction::print(int id_production)
{
    SqlResult r = gpSql->queryFast(
                "SELECT "
                "p.id, p.control, p.quantity_out, p.ctrl_msg, p.dt, "
                "t.id AS task_id, t.product AS task_product, t.dt AS task_dt, "
                "c.name AS client_name, "
                "package_type.name AS package_type_name, "
                "product_type.name AS product_type_name, "
                "m.name AS material_name, "
                "w.name AS worker_name, "
                "machine.name AS machine_name "
                "FROM production as p "
                "LEFT JOIN task as t ON  p.id_task = t.id "
                "LEFT JOIN client as c ON  t.id_client = c.id "
                "LEFT JOIN package_type ON  t.id_package_type = package_type.id "
                "LEFT JOIN product_type ON  t.id_product_type = product_type.id "
                "LEFT JOIN material AS m ON  t.id_material = m.id "
                "LEFT JOIN machine ON t.id_machine = machine.id "
                "LEFT JOIN worker AS w ON  p.id_worker = w.id "
                "WHERE p.id = ?", Sql::ARGS1(id_production));


    QString html = Common::fileReadAll(":/etc/print/warranty_card_template.html");

    html.replace("{cardid}", r.byName("task_id").toString());
    html.replace("{id_task}", QString("%1/%2").arg(r.byName("id").toString()).arg(r.byName("task_dt").toDateTime().toString("dd.MM")) );
    html.replace("{client}", r.byName("client_name").toString() );
    html.replace("{date}", QDateTime::currentDateTime().toString("hh:mm:ss/dd.MM"));
    html.replace("{product}", r.byName("product_type_name").toString() );
    html.replace("{assort}", r.byName("task_product").toString() );
    html.replace("{type}", r.byName("package_type_name").toString() );
    html.replace("{machine}", r.byName("machine_name").toString() );
    html.replace("{username}", r.byName("worker_name").toString() );
    html.replace("{material}", r.byName("material_name").toString()  );
    html.replace("{control}", r.byName("control").toString()  );
    html.replace("{printed}", r.byName("quantity_out").toString()  );
    html.replace("{ctrl_msg}", r.byName("ctrl_msg").toString()  );


    QString path = "warranty_card.html";
    QFile f(path);
    if( !f.open(QIODevice::WriteOnly))
    {
        MessageBox::error("Грешка при изпечатването!", QString("Гаранционната карта не може да бъде изпечатана. Проблем при отваряне на файл:%1.").arg(path));
        return;
    }

    QByteArray ba = html.toUtf8();
    if( f.write(ba) != ba.length() )
    {
        MessageBox::error("Грешка при изпечатването!", QString("Гаранционната карта не може да бъде изпечатана. Проблем при запис на файл: %1.").arg(path) );
        return;
    }

    QFile::copy(":/etc/print/icon.png", "icon.png");
    QFile::copy(":/etc/print/warranty_card.css", "warranty_card.css");

    QFileInfo fi(path);
    QUrl url = QUrl::fromLocalFile(fi.absoluteFilePath());
	// ui->webView->load(url);
}



void WidgetProduction::onPrintPageLoaded(bool ok)
{
    QPrinterInfo pi = pi.defaultPrinter();
    QPrinter* printer = new QPrinter(pi);
	// ui->webView->print(printer);
    delete printer;
}



void WidgetProduction::activate()
{
    updateStatus();
    ui->editTestSheets->showKeyboard();
}

void WidgetProduction::clear()
{
    mPalettesCount = 0;
    CommonGUI::tableClear(ui->table);
    ui->editMsg->clear();
    ui->editPrinted->clear();
    ui->editMsg->clear();
    ui->labelStatistics->clear();
}



void WidgetProduction::on_btnNewPalette_clicked()
{
    if( ui->editPrinted->text().isEmpty())
    {
        MessageBox::error("Липсват данни!", "Моля попълненете полето с изпечатаната продукция!" );
        ui->editPrinted->showKeyboard();
        return;
    }


    if( ui->editTestSheets->text().isEmpty())
    {
        MessageBox::error("Липсват данни!", "Моля попълненете полето с контролните листи!" );
        ui->editTestSheets->showKeyboard();
        return;
    }

    if( ui->editMsg->text().isEmpty())
    {
        MessageBox::error("Липсват данни!", "Моля попълненете полето с контролното съобщение!" );
        ui->editMsg->showKeyboard();
        return;
    }

    if( !MessageBox::question("Палета е приключен?", gpMainWindow->hasPrevOperation() ? "Приключване на палета и добавяне в базата данни?" : "Приключване на палета и печатане на Гаранционна гарта?" ))
    {
        return;
    }

    gpMainWindow->getNumpad().hide();

    addNewPalette();
}

void WidgetProduction::on_editTestSheets_returnPressed()
{
    ui->editPrinted->showKeyboard();

}

void WidgetProduction::on_editPrinted_returnPressed()
{
    ui->editMsg->showKeyboard();
}

void WidgetProduction::on_editMsg_returnPressed()
{

}
