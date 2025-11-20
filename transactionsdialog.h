#ifndef TRANSACTIONSDIALOG_H
#define TRANSACTIONSDIALOG_H

#include <QDialog>
#include <QString>
#include <vector>
#include "db.hpp"

namespace Ui {
class TransactionsDialog;
}

class TransactionsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TransactionsDialog(const std::string& accountNumber,
                                QWidget *parent = nullptr);
    ~TransactionsDialog();

private:
    void loadTransactions(const std::string& accountNumber);

    Ui::TransactionsDialog *ui;
};

#endif
