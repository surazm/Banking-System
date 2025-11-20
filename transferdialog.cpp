#include "transferdialog.h"
#include "ui_transferdialog.h"

TransferDialog::TransferDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TransferDialog)
{
    ui->setupUi(this);
    setWindowTitle("Transfer Funds");

    // Ensure combos have items (Checking/Savings)
    if (ui->fromBucketCombo->count() == 0) {
        ui->fromBucketCombo->addItem("Chequing");
        ui->fromBucketCombo->addItem("Savings");
    }
    if (ui->toBucketCombo->count() == 0) {
        ui->toBucketCombo->addItem("Chequing");
        ui->toBucketCombo->addItem("Savings");
    }

    ui->fromBucketCombo->setCurrentIndex(0); // default: Checking → …
    ui->toBucketCombo->setCurrentIndex(0);   // … to Checking (change as you like)

    ui->destAccountEdit->setText("");
    ui->amountEdit->setText("");
    ui->destAccountEdit->setFocus();
}


TransferDialog::~TransferDialog()
{
    delete ui;
}

QString TransferDialog::destAccountText() const
{
    return ui->destAccountEdit->text().trimmed();
}

QString TransferDialog::amountText() const
{
    return ui->amountEdit->text().trimmed();
}
