//23100011076 ELANUR USŞEN
#include "kitapp.h"
#include "ui_kitapp.h"

kitapp::kitapp(QSqlDatabase db,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::kitapp)
{
    ui->setupUi(this);
    sorgu= new QSqlQuery(db);
    this->showMaximized();
    listele();

}

kitapp::~kitapp()
{
    delete ui;
}

void kitapp::listele()
{
    sorgu->prepare("select * from kitap");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","sorgu calıstırılamadı");
        return;
    }
    model= new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tw_kitap->setModel(model);
}

void kitapp::on_tw_kitap_clicked(const QModelIndex &index)
{
    ui->ln_no->setText(model->index(index.row(),0).data().toString());
    ui->ln_ad->setText(model->index(index.row(),1).data().toString());
    ui->ln_stok->setText(model->index(index.row(),2).data().toString());
    int kitapNo = model->index(index.row(), 0).data().toInt();

    sorgu->prepare("select * from odunc_alinan where kitap_no=?");
    sorgu->addBindValue(kitapNo);
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","KİTAP LİSTELEME calıstırılamadı");
        return;
    }
    model1= new QSqlQueryModel();
    model1->setQuery(*sorgu);
    ui->tw_odunc->setModel(model1);

    sorgu->prepare("select * from odunc_teslim_edilen where kitap_no=?");
    sorgu->addBindValue(kitapNo);
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","KİTAP LİSTELEME calıstırılamadı");
        return;
    }
    model2= new QSqlQueryModel();
    model2->setQuery(*sorgu);
    ui->tw_odunconce->setModel(model2);
}


void kitapp::on_btn_kayit_clicked()
{
    if(ui->ln_ad->text()=="" || ui->ln_stok->text()=="")
    {
        QMessageBox::critical(this,"HATA","🌸 GEREKLİ ALANLARI DOLDURURNUZ LÜTFEN... 🌸");
        return;
    }

    sorgu->prepare("insert into kitap(kitap_ad,kitap_sayisi) values(?,?)");
    sorgu->addBindValue(ui->ln_ad->text());
    sorgu->addBindValue(ui->ln_stok->text().toInt());
    if(!sorgu->exec())
    {

        QMessageBox::critical(this, "Hata", "kayit gerçekleştirilemedi");
        return;
    }
    listele();
}


void kitapp::on_btn_guncelle_clicked()
{
    sorgu->prepare("update kitap set kitap_ad=?,kitap_sayisi=? where kitap_no=?");
    sorgu->addBindValue(ui->ln_ad->text());
    sorgu->addBindValue(ui->ln_stok->text().toInt());
    sorgu->addBindValue(ui->ln_no->text().toInt());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","guncelleme calıstırılamadı");
        return;
    }
    listele();
}


void kitapp::on_btn_sil_clicked()
{
    if(ui->ln_ad->text()=="" || ui->ln_stok->text()=="")
    {
        QMessageBox::critical(this,"HATA","🌸 GEREKLİ ALANLARI DOLDURURNUZ LÜTFEN... 🌸");
        return;
    }
    sorgu->prepare("select * from odunc_alinan where kitap_no=?");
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
        QMessageBox::critical(this,"HATA","📌BU KİTAP SİLİNEMEZ.\n📌BU KİTAP BİR ÜYEYE ÖDÜNÇ VERİLMİŞTİR...");
        return;
    }
    else
    {
        sorgu->prepare("delete from kitap where kitap_no=?");
        sorgu->addBindValue(ui->ln_no->text().toInt());
        if(!sorgu->exec())
        {
            QMessageBox::critical(this, "Hata", "Silme 4 başarısız");
            return;
        }
        listele();
    }
}

