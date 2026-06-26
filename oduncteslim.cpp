//23100011076 ELANUR USŞEN
#include "oduncteslim.h"
#include "ui_oduncteslim.h"

oduncteslim::oduncteslim(QSqlDatabase db,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::oduncteslim)
{
    ui->setupUi(this);
    sorgu= new QSqlQuery(db);
    listele();
}

oduncteslim::~oduncteslim()
{
    delete ui;
}

void oduncteslim::listele()
{
    sorgu->prepare("select * from odunc_alinan");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","sorgu calıstırılamadı");
        return;
    }
    model= new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tw_1->setModel(model);

    sorgu->prepare("select * from odunc_teslim_edilen ");
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","KİTAP LİSTELEME calıstırılamadı");
        return;
    }
    model2= new QSqlQueryModel();
    model2->setQuery(*sorgu);
    ui->tw_2->setModel(model2);
}

void oduncteslim::on_tw_1_clicked(const QModelIndex &index)
{
    model = new QSqlQueryModel();
    model->setQuery("SELECT * from odunc_alinan");
    ui->ln_uyeno->setText(model->index(index.row(),0).data().toString());
    ui->ln_kitapno->setText(model->index(index.row(),1).data().toString());
}


void oduncteslim::on_btn_ver_clicked()
{
    int ag,aa,ay,vg,va,vy;
    QString almadate,vermedate;
    int borc;
    sorgu->prepare("select * from odunc_alinan where uye_no=? and kitap_no=?");
    sorgu->addBindValue(ui->ln_uyeno->text().toInt());
    sorgu->addBindValue(ui->ln_kitapno->text().toInt());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","KİTAP LİSTELEME calıstırılamadı");
        return;
    }
    while(sorgu->next())
    {
        almadate=sorgu->value(("odunc_alma_tarihi")).toString();
    }
    vermedate=ui->dateEdit->date().toString("d/M/yyyy");

    QDate almaTarihi = QDate::fromString(almadate, "d/M/yyyy");
    QDate vermeTarihi = QDate::fromString(vermedate, "d/M/yyyy");
    int fark = almaTarihi.daysTo(vermeTarihi);
    borc = 0;
    if (fark > 15) {
        borc = (fark - 15) * 4;
    }

    sorgu->prepare("insert into odunc_teslim_edilen(uye_no,kitap_no,alma_tarihi,verme_tarihi,borc) values(?,?,?,?,?)");
    sorgu->addBindValue(ui->ln_uyeno->text().toInt());
    sorgu->addBindValue(ui->ln_kitapno->text().toInt());
    sorgu->addBindValue(almadate);
    sorgu->addBindValue(vermedate);
    sorgu->addBindValue(borc);

    if(!sorgu->exec())
    {

        QMessageBox::critical(this, "Hata", "kayit gerçekleştirilemedi ");
        return;
    }
    listele();
    sorgu->prepare("DELETE FROM odunc_alinan WHERE uye_no = ? AND kitap_no = ? AND odunc_alma_tarihi = ?");
    sorgu->addBindValue(ui->ln_uyeno->text().toInt());
    sorgu->addBindValue(ui->ln_kitapno->text().toInt());
    sorgu->addBindValue(almadate);
    if (!sorgu->exec()) {
        QMessageBox::critical(this, "Hata", "Kayıt silinirken hata oluştu.");
        return;
    }
    listele();
}

