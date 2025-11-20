#include "depositdialog.h"
#include "ui_depositdialog.h"

DepositDialog::DepositDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DepositDialog)
{
    ui->setupUi(this);
    setWindowTitle("Deposit Funds");

    // Ensure the combo has items (if not set in .ui)
    if (ui->bucketCombo->count() == 0) {
        ui->bucketCombo->addItem("Checking");
        ui->bucketCombo->addItem("Savings");
    }
    ui->bucketCombo->setCurrentIndex(0); // default to Checking

    ui->amountEdit->setText("");
    ui->amountEdit->setFocus();
}


DepositDialog::~DepositDialog()
{
    delete ui;
}

QString DepositDialog::amountText() const
{
    return ui->amountEdit->text().trimmed();
}
