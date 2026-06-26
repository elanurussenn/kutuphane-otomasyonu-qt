//23100011076 ELANUR USŞEN
#include "uye.h"
#include "ui_uye.h"

uye::uye(QSqlDatabase db,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::uye)
{
    ui->setupUi(this);
    this->showMaximized();
    sorgu= new QSqlQuery(db);
    listele();
}

uye::~uye()
{
    delete ui;
}


void uye::listele()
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
}

void uye::on_tw_uye_clicked(const QModelIndex &index)
{
    ui->ln_no->setText(model->index(index.row(),0).data().toString());
    ui->ln_ad->setText(model->index(index.row(),1).data().toString());
    ui->ln_soyad->setText(model->index(index.row(),2).data().toString());
}


void uye::on_btn_kayit_clicked()
{

    if(ui->ln_ad->text()=="" || ui->ln_soyad->text()=="")
    {
        QMessageBox::critical(this,"HATA","🌸 GEREKLİ ALANLARI DOLDURURNUZ LÜTFEN... 🌸");
        return;
    }

    sorgu->prepare("insert into üye(uye_ad,uye_soyad) values(?,?)");
    sorgu->addBindValue(ui->ln_ad->text());
    sorgu->addBindValue(ui->ln_soyad->text());
    if(!sorgu->exec())
    {

        QMessageBox::critical(this, "Hata", "kayit gerçekleştirilemedi");
        return;
    }
    listele();
}



void uye::on_btn_guncelle_clicked()
{
    if(ui->ln_ad->text()=="" || ui->ln_soyad->text()=="")
    {
        QMessageBox::critical(this,"HATA","🌸 GEREKLİ ALANLARI DOLDURURNUZ LÜTFEN... 🌸");
        return;
    }
    sorgu->prepare("update üye set uye_ad=?,uye_soyad=? where uye_no=?");
    sorgu->addBindValue(ui->ln_ad->text());
    sorgu->addBindValue(ui->ln_soyad->text());
    sorgu->addBindValue(ui->ln_no->text());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","guncelleme calıstırılamadı");
        return;
    }
    listele();
}


void uye::on_btn_sil_clicked()
{
    if(ui->ln_ad->text()=="" || ui->ln_soyad->text()=="")
    {
        QMessageBox::critical(this,"HATA","🌸 GEREKLİ ALANLARI DOLDURURNUZ LÜTFEN... 🌸");
        return;
    }
    sorgu->prepare("select * from odunc_alinan where uye_no=?");
    sorgu->addBindValue(ui->ln_no->text().toInt());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","silme calıstırılamadı");
        return;
    }
    int sayac=0;
    while (sorgu->next())
    {
        sayac++;
    }
    if(sayac!=0)
    {
        QMessageBox::critical(this,"HATA","📌BU ÜYE SİLİNEMEZ.\n📌ÜYENİN HENÜZ TESLİM ETMEDİĞİ KİTAPLAR VARDIR...");
         return;
    }
    else
    {
        sorgu->prepare("delete from üye where uye_no=?");
        sorgu->addBindValue(ui->ln_no->text().toInt());
        if(!sorgu->exec())
        {
            QMessageBox::critical(this, "Hata", "Silme 4 başarısız");
            return;
        }
        listele();
    }

}

