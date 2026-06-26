#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <uye.h>
#include <kitapp.h>
#include <oduncalmaa.h>
#include <oduncteslim.h>
//23100011076 ELANUR USŞEN
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void anasayfa();


private slots:

    void on_btn_uye_clicked();

    void on_btn_kitap_clicked();

    void on_btn_oduncAlma_clicked();

    void on_btn_teslim_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE");
    QSqlTableModel* model1;
};
#endif // MAINWINDOW_H
