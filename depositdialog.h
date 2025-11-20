#ifndef DEPOSITDIALOG_H
#define DEPOSITDIALOG_H

#include <QDialog>
#include <QString>

namespace Ui {
class DepositDialog;
}

class DepositDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DepositDialog(QWidget *parent = nullptr);
    ~DepositDialog();

    // returns the amount (as string) typed by the user
    QString amountText() const;

private:
    Ui::DepositDialog *ui;
};

#endif
