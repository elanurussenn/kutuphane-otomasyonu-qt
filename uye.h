//23100011076 ELANUR USŞEN
#ifndef UYE_H
#define UYE_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>


namespace Ui {
class uye;
}

class uye : public QDialog
{
    Q_OBJECT

public:
    explicit uye(QSqlDatabase,QWidget *parent = nullptr);
    ~uye();
    void listele();

private slots:
    void on_tw_uye_clicked(const QModelIndex &index);

    void on_btn_kayit_clicked();


    void on_btn_guncelle_clicked();

    void on_btn_sil_clicked();

private:
    Ui::uye *ui;
    QSqlQueryModel *model;
    QSqlQuery *sorgu;
};

#endif // UYE_H
