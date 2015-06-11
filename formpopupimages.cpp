#include <QLayout>
#include <QLabel>
#include <QScrollArea>

#include "formpopupimages.h"
#include "ui_formpopupimages.h"
#include "tools.h"
#include "messagebox.h"
#include "mainwindow.h"

FormPopupImages::FormPopupImages(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormPopupImages)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setFocusPolicy(Qt::NoFocus);

    setStyleSheet( "background-image: url(:/etc/images/background.png);color:#084638;" );
    CommonGUI::setButtonSyle(ui->btnClose, 22 );

    CommonGUI::setFont(ui->tabWidget, 16);

    hide();
}

FormPopupImages::~FormPopupImages()
{
    delete ui;
}

void FormPopupImages::popup()
{
    show();

    QPropertyAnimation* anim = new QPropertyAnimation(this, "geometry");
    anim->setDuration(200);// chose the value that fits you
    anim->setStartValue( QRect(CommonGUI::widgetGetCenterPosition(parentWidget(), this), QSize(0,0)) );
    anim->setEasingCurve(QEasingCurve::OutSine);
    anim->setEndValue(QRect( parentWidget()->pos(), parentWidget()->size()));
    anim->start(QPropertyAnimation::DeleteWhenStopped);

}

void FormPopupImages::load(int id_task)
{
    // clear all tabs
    int count = ui->tabWidget->count();
    for( int i = 0; i < count; i++ )
    {
        QWidget* tab = ui->tabWidget->widget(i);
        ui->tabWidget->removeTab(0);
        delete tab;
    }

    SqlResult r = gpSql->queryFast("SELECT id, title, data FROM image WHERE id_task=?", Sql::ARGS1(id_task));
    if( r.isError())
    {
        MessageBox::error("Грешка при четенето от БД!", "Моля, опитайте след малко отново или потърсете помощ от Администратора." );
        return;
    }

    // fill images
    for( int row = 0; row < r.rowsCount(); row ++)
    {
        QString title = r.byName("title", row).toString();

        QPixmap pixmap;
        if(!pixmap.loadFromData(r.byName("data", row).toByteArray()))
        {
            MessageBox::error("Невалидно изображение!", QString("Изображението \"%1\" е с грешен формат!").arg(title));
            return;
        }

        QWidget* tab = new QWidget(ui->tabWidget);
        QVBoxLayout* layout = new QVBoxLayout(tab);
        tab->setLayout(layout);

        QLabel* imageLabel = new QLabel;
        imageLabel->setBackgroundRole(QPalette::Base);
        imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        imageLabel->setScaledContents(true);

        QScrollArea* scrollArea = new QScrollArea;
        scrollArea->setBackgroundRole(QPalette::Dark);
        scrollArea->setWidget(imageLabel);
        layout->addWidget(scrollArea);

        imageLabel->setPixmap(pixmap);
        imageLabel->adjustSize();

        //tab->setStyleSheet("background-color:#00724f;color:white;");

        ui->tabWidget->addTab(tab, title);
    }
}

void FormPopupImages::on_btnClose_clicked()
{
    hide();
}
