#include "withdrawdialog.h"
#include "ui_withdrawdialog.h"

WithdrawDialog::WithdrawDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::WithdrawDialog)
{
    ui->setupUi(this);
    setWindowTitle("Withdraw Funds");
    if (ui->bucketCombo->count() == 0) {
        ui->bucketCombo->addItem("Checking");
        ui->bucketCombo->addItem("Savings");
    }
    ui->bucketCombo->setCurrentIndex(0);

    ui->amountEdit->setText("");
    ui->amountEdit->setFocus();
}

WithdrawDialog::~WithdrawDialog()
{
    delete ui;
}

QString WithdrawDialog::amountText() const
{
    return ui->amountEdit->text().trimmed();
}
