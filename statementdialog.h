#pragma once
#include <QDialog>
#include "db.hpp"

namespace Ui { class StatementDialog; }

class StatementDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StatementDialog(const std::string& accountNumber, QWidget *parent = nullptr);
    ~StatementDialog();

private slots:
    void on_generateButton_clicked();
    void on_saveCsvButton_clicked();

private:
    void fillTable(const DbMonthlyStatement& st);
    static QString money(int64_t cents);

private:
    Ui::StatementDialog *ui;
    std::string m_account;     // current account_number
    DbMonthlyStatement m_last; // keep last result for CSV export
};
