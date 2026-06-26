//23100011076 ELANUR USŞEN
#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->showMaximized();
    anasayfa();
    db.setDatabaseName("C:/Users/Elanur/Desktop/kutuphane_otomasyonu.db");
    if(!db.open())
    {
        ui->statusbar->showMessage("ÜZGÜNÜM VERİ TABANINA BAĞLANILAMADI... 😞");
    }
    else
    {
        ui->statusbar->showMessage("VERİ TABANINA BAŞARIYLA BAĞLANILDI... 🧚‍");
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::anasayfa()
{

    ui->btn_uye->setStyleSheet("background: transparent; border: none;");
    ui->btn_uye->setIcon(QIcon(":/resimler/images/user.jpg"));
    ui->btn_uye->setIconSize(QSize(180,180));

    ui->btn_kitap->setStyleSheet("background: transparent; border: none;");
    ui->btn_kitap->setIcon(QIcon(":/resimler/images/book.jpg"));
    ui->btn_kitap->setIconSize(QSize(180,180));

    ui->btn_oduncAlma->setStyleSheet("background: transparent; border: none;");
    ui->btn_oduncAlma->setIcon(QIcon(":/resimler/images/odunc_1.jpg"));
    ui->btn_oduncAlma->setIconSize(QSize(180,180));

    ui->btn_teslim->setStyleSheet("background: transparent; border: none;");
    ui->btn_teslim->setIcon(QIcon(":/resimler/images/odunc_2.jpg"));
    ui->btn_teslim->setIconSize(QSize(180,180));

}


void MainWindow::on_btn_uye_clicked()
{
    uye* uyeler = new uye(db,this);
    uyeler->show();
}


void MainWindow::on_btn_kitap_clicked()
{
    kitapp* kitaplar= new kitapp(db,this);
    kitaplar->show();
}


void MainWindow::on_btn_oduncAlma_clicked()
{
    oduncAlmaa* odunc=new oduncAlmaa(db,this);
    odunc->show();
}


void MainWindow::on_btn_teslim_clicked()
{
    oduncteslim* teslim=new oduncteslim(db,this);
    teslim->show();
}

