//23100011076 ELANUR USŞEN
#include "oduncalmaa.h"
#include "ui_oduncalmaa.h"

oduncAlmaa::oduncAlmaa(QSqlDatabase db,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::oduncAlmaa)
{
    ui->setupUi(this);
    sorgu= new QSqlQuery(db);
    listele();
}

oduncAlmaa::~oduncAlmaa()
{
    delete ui;
}

void oduncAlmaa::listele()
{
    sorgu->prepare("select * from üye");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","sorgu calıstırılamadı");
        return;
    }
    model= new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tw_uye->setModel(model);

    sorgu->prepare("select * from kitap");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","sorgu calıstırılamadı");
        return;
    }
    model= new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tw_kitap->setModel(model);

    sorgu->prepare("select * from odunc_alinan");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","sorgu calıstırılamadı");
        return;
    }
    model= new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tw_oduncAlinan->setModel(model);
}

void oduncAlmaa::on_tw_uye_clicked(const QModelIndex &index)
{
    model = new QSqlQueryModel();
    model->setQuery("SELECT * from üye");
    ui->ln_uyeNo->setText(model->index(index.row(),0).data().toString());
}


void oduncAlmaa::on_tw_kitap_clicked(const QModelIndex &index)
{
    model = new QSqlQueryModel();
    model->setQuery("SELECT * from kitap");
    ui->ln_kitapNo->setText(model->index(index.row(),0).data().toString());
}


void oduncAlmaa::on_btn_oduncAl_clicked()
{
    sorgu->prepare("select * from odunc_alinan where uye_no=? and kitap_no=?");
    sorgu->addBindValue(ui->ln_uyeNo->text().toInt());
    sorgu->addBindValue(ui->ln_kitapNo->text().toInt());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","KİTAP LİSTELEME calıstırılamadı");
        return;
    }
    int syc=0;
    while(sorgu->next())
    {
        syc++;
    }
    if (syc!=0)
    {
        QMessageBox::critical(this,"HATA","📌BU ÜYE KİTABIN BİRİNİ ŞUAN ÖDÜNÇ ALMIŞ TEKRAR ÖDÜNÇ VERİLEMEZ...");
    }
    else
    {
        int kitap_sayisi=0;
        sorgu->prepare("select * from kitap where kitap_no=?");
        sorgu->addBindValue(ui->ln_kitapNo->text().toInt());
        if (!sorgu->exec()) {
            QMessageBox::critical(this, "Hata", "Sorgu çalıştırılamadı");
            return;
        }
        while(sorgu->next())
        {
            kitap_sayisi=sorgu->value("kitap_sayisi").toInt();
            if (kitap_sayisi <= 0) {
                QMessageBox::critical(this, "Hata", "📌BU KİTAP STOKTA YOK ÖDÜNÇ VERİLEMEZ!");
                return;
            }
        }
        sorgu->prepare("insert into odunc_alinan(uye_no,kitap_no,odunc_alma_tarihi) values(?,?,?)");
        sorgu->addBindValue(ui->ln_uyeNo->text().toInt());
        sorgu->addBindValue(ui->ln_kitapNo->text().toInt());
        sorgu->addBindValue(ui->dateEdit->date().toString("d/M/yyyy"));
        if(!sorgu->exec())
        {

            QMessageBox::critical(this, "Hata", "kayit gerçekleştirilemedi");
            return;
        }
        kitap_sayisi--;
        sorgu->prepare("update kitap set kitap_sayisi=? where kitap_no = ?");
        sorgu->addBindValue(kitap_sayisi);
        sorgu->addBindValue(ui->ln_kitapNo->text().toInt());
        if (!sorgu->exec()) {
            QMessageBox::critical(this, "Hata", "Stok güncellenemedi " );
            return;
        }
        listele();
    }
}

