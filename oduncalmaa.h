//23100011076 ELANUR USŞEN
#ifndef ODUNCALMAA_H
#define ODUNCALMAA_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>


namespace Ui {
class oduncAlmaa;
}

class oduncAlmaa : public QDialog
{
    Q_OBJECT

public:
    explicit oduncAlmaa(QSqlDatabase,QWidget *parent = nullptr);
    ~oduncAlmaa();
    void listele();

private slots:
    void on_tw_uye_clicked(const QModelIndex &index);

    void on_tw_kitap_clicked(const QModelIndex &index);

    void on_btn_oduncAl_clicked();

private:
    Ui::oduncAlmaa *ui;
    QSqlQueryModel *model;
    QSqlQuery *sorgu;
};

#endif // ODUNCALMAA_H
