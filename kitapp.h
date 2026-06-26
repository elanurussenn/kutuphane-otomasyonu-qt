//FERDA NUR HOCAM BEN DB DOSYASINI BUILDE KOYUNCA HATA ALIYORUM SIZIN YANINIZA GELMISTIK BUNUN ICIN BURADA BELIRTMEMIZI SOYLEMISTINIZ
//23100011076 ELANUR USŞEN
#ifndef KITAPP_H
#define KITAPP_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QSqlError>


namespace Ui {
class kitapp;
}

class kitapp : public QDialog
{
    Q_OBJECT

public:
    explicit kitapp(QSqlDatabase,QWidget *parent = nullptr);
    ~kitapp();
    void listele();

private slots:
    void on_tw_kitap_clicked(const QModelIndex &index);

    void on_btn_kayit_clicked();

    void on_btn_guncelle_clicked();

    void on_btn_sil_clicked();

private:
    Ui::kitapp *ui;
    QSqlQueryModel *model;
    QSqlQuery *sorgu;
    QSqlQueryModel* model1;
    QSqlQueryModel* model2;
};

#endif // KITAPP_H
