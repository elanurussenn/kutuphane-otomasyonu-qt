//23100011076 ELANUR USŞEN
#ifndef ODUNCTESLIM_H
#define ODUNCTESLIM_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QStringList>

namespace Ui {
class oduncteslim;
}

class oduncteslim : public QDialog
{
    Q_OBJECT

public:
    explicit oduncteslim(QSqlDatabase,QWidget *parent = nullptr);
    ~oduncteslim();
    void listele();

private slots:
    void on_tw_1_clicked(const QModelIndex &index);

    void on_btn_ver_clicked();

private:
    Ui::oduncteslim *ui;
    QSqlQueryModel *model;
    QSqlQuery *sorgu;
    QSqlQueryModel *model2;
};

#endif // ODUNCTESLIM_H
