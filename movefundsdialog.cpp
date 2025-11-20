#include "movefundsdialog.h"
#include "ui_movefundsdialog.h"
#include <QMessageBox>

static QString normBucket(QString s) {
    s = s.trimmed().toLower();
    // treat “chequing”, “checking”, etc. as "checking"
    if (s.startsWith("sav")) return "savings";
    return "checking";
}

bool MoveFundsDialog::parseAmountToCents(const QString& text, long long& outCents) const
{
    outCents = 0;
    const QString t = text.trimmed();
    if (t.isEmpty()) return false;

    std::string s = t.toStdString();
    size_t dot = s.find('.');
    std::string dollarsStr = (dot == std::string::npos) ? s : s.substr(0, dot);
    std::string centsStr   = (dot == std::string::npos) ? "0" : s.substr(dot + 1);

    if (centsStr.size() > 2) centsStr = centsStr.substr(0, 2);
    while (centsStr.size() < 2) centsStr.push_back('0');

    long long d = 0, c = 0;
    try {
        if (!dollarsStr.empty() && dollarsStr != "-" && dollarsStr != "+")
            d = std::stoll(dollarsStr);
        c = std::stoll(centsStr);
    } catch (...) {
        return false;
    }
    const bool negative = (!dollarsStr.empty() && dollarsStr[0] == '-');
    outCents = (negative ? -1 : 1) * (std::llabs(d) * 100 + c);
    return true;
}


MoveFundsDialog::MoveFundsDialog(const DbAccount& acct, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MoveFundsDialog)
    , m_account(acct)
{
    ui->setupUi(this);
    setWindowTitle("Move Funds");

    // Ensure combos have items if not set in .ui
    if (ui->fromBucketCombo->count() == 0) {
        ui->fromBucketCombo->addItem("Chequing"); // shown label; normalized later
        ui->fromBucketCombo->addItem("Savings");
    }
    if (ui->toBucketCombo->count() == 0) {
        ui->toBucketCombo->addItem("Chequing");
        ui->toBucketCombo->addItem("Savings");
    }
    ui->fromBucketCombo->setCurrentIndex(0);
    ui->toBucketCombo->setCurrentIndex(1);

    ui->amountEdit->setPlaceholderText("e.g., 25.50");
    ui->statusLabel->setWordWrap(true);
    ui->statusLabel->setText(" ");

    // IMPORTANT: prevent Designer's auto-accept from closing the dialog before we validate.
    // (If you already removed accepted()→accept() in the .ui, this is harmless.)
    disconnect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &MoveFundsDialog::onAccepted);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &MoveFundsDialog::onRejected);
}

MoveFundsDialog::~MoveFundsDialog()
{
    delete ui;
}

void MoveFundsDialog::onAccepted()
{
    ui->statusLabel->setText(" ");

    const QString fromSub = normBucket(ui->fromBucketCombo->currentText());
    const QString toSub   = normBucket(ui->toBucketCombo->currentText());
    const QString amtStr  = ui->amountEdit->text();

    // Same-bucket guard: chequing→chequing or savings→savings
    if (fromSub == toSub) {
        ui->statusLabel->setText("Please choose different source and destination (e.g., Chequing → Savings).");
        return;
    }

    long long amountCents = 0;
    if (!parseAmountToCents(amtStr, amountCents) || amountCents <= 0) {
        ui->statusLabel->setText("Enter a valid positive amount (e.g., 25.50).");
        return;
    }

    // Execute move
    const bool ok = db_moveBetweenBuckets(
        m_account.account_number,
        fromSub.toStdString(),
        toSub.toStdString(),
        amountCents
        );
    if (!ok) {
        ui->statusLabel->setText("Move failed. Check funds and try again.");
        return;
    }

    accept(); // success → close; MainWindow will refresh
}

void MoveFundsDialog::onRejected()
{
    reject();
}
