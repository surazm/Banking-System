#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "db.hpp"
#include "depositdialog.h"
#include "withdrawdialog.h"
#include "transferdialog.h"
#include "transactionsdialog.h"
#include "updateinfodialog.h"
#include "movefundsdialog.h"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // new constructor: we accept the logged-in account
    explicit MainWindow(const DbAccount& acct, QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void logoutRequested();

private slots:
    void on_depositButton_clicked();
    void on_withdrawButton_clicked();
    void on_transferButton_clicked();
    void on_historyButton_clicked();
    void on_updateInfoButton_clicked();
    void on_logoutButton_clicked();
    void on_moveButton_clicked();
    void on_statementButton_clicked();
    void on_closeAccountButton_clicked();

private:
    void refreshAccountDisplay();                 // pulls latest balances, updates labels
    static bool parseAmountToCents(const QString& text, long long& outCents);

    Ui::MainWindow *ui;
    DbAccount m_account; // stores current user's account info
};

#endif
