#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "statementdialog.h"

#include <QMessageBox>
#include <QString>
#include <QComboBox>
#include <iomanip>
#include <sstream>

static QString fmtCents(long long cents)
{
    bool neg = (cents < 0);
    long long absC = neg ? -cents : cents;
    long long dollars = absC / 100;
    long long rem = absC % 100;

    std::ostringstream os;
    if (neg) os << "-";
    os << "$" << dollars << "." << std::setw(2) << std::setfill('0') << rem;
    return QString::fromStdString(os.str());
}

MainWindow::MainWindow(const DbAccount& acct, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_account(acct)
{
    ui->setupUi(this);
    setWindowTitle("Bank Dashboard");


    // load the data and show it
    refreshAccountDisplay();
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::parseAmountToCents(const QString& text, long long& outCents)
{
    outCents = 0;
    QString t = text.trimmed();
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

    long long sign = 1;
    if (!dollarsStr.empty() && dollarsStr[0] == '-') sign = -1;

    outCents = sign * (std::llabs(d) * 100 + c);
    return true;
}

// Refresh to fetch any updates on the UI
void MainWindow::refreshAccountDisplay()
{
    // Re-fetch from DB so we always show the latest balances and name
    DbAccount latest;
    if (db_getAccount(m_account.account_number, latest)) {
        m_account = latest;
    }

    ui->welcomeLabel->setText(
        QString("Welcome, %1!").arg(QString::fromStdString(m_account.holder_name))
        );

    ui->accountNumberLabel->setText(
        QString("Account # %1").arg(QString::fromStdString(m_account.account_number))
        );

    // Show BOTH balances in the existing balanceLabel (multi-line)
    ui->cardFrame->setText(
        QString("Balances:\n\nChequing: %1\n\nSavings:  %2\n\nTotal: %3")
            .arg(fmtCents(m_account.checking_balance_cents))
            .arg(fmtCents(m_account.savings_balance_cents))
            .arg(fmtCents(m_account.savings_balance_cents + m_account.checking_balance_cents))
        );
}

// ---------------- Button slots ----------------

// Deposit
void MainWindow::on_depositButton_clicked()
{
    DepositDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    const QString amtStr = dlg.amountText().trimmed();
    if (amtStr.isEmpty()) { QMessageBox::warning(this, "Error", "Please enter an amount."); return; }

    long long amountCents = 0;
    if (!parseAmountToCents(amtStr, amountCents) || amountCents <= 0) {
        QMessageBox::warning(this, "Error", "Invalid amount format (must be positive).");
        return;
    }

    // Try to discover bucket combo inside the dialog by objectName
    QString sub = "checking"; // default
    if (auto combo = dlg.findChild<QComboBox*>("bucketCombo")) {
        sub = combo->currentText().toLower();
        if (sub != "checking" && sub != "savings") sub = "checking";
    }

    bool ok = db_deposit(m_account.account_number, amountCents, sub.toStdString());
    if (!ok) { QMessageBox::critical(this, "Error", "Deposit failed."); return; }

    refreshAccountDisplay();
    QMessageBox::information(this, "Success", "Deposit completed.");
}

// Withdraw
void MainWindow::on_withdrawButton_clicked()
{
    WithdrawDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    const QString amtStr = dlg.amountText().trimmed();
    if (amtStr.isEmpty()) { QMessageBox::warning(this, "Error", "Please enter an amount."); return; }

    long long amountCents = 0;
    if (!parseAmountToCents(amtStr, amountCents) || amountCents <= 0) {
        QMessageBox::warning(this, "Error", "Invalid amount format (must be positive).");
        return;
    }

    QString sub = "checking"; // default
    if (auto combo = dlg.findChild<QComboBox*>("bucketCombo")) {
        sub = combo->currentText().toLower();
        if (sub != "checking" && sub != "savings") sub = "checking";
    }

    bool ok = db_withdraw(m_account.account_number, amountCents, sub.toStdString());
    if (!ok) {
        QMessageBox::critical(this, "Error", "Withdraw failed. Insufficient funds or error.");
        return;
    }

    refreshAccountDisplay();
    QMessageBox::information(this, "Success", "Withdrawal completed.");
}

// Transfer
void MainWindow::on_transferButton_clicked()
{
    TransferDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    const QString destAcct = dlg.destAccountText().trimmed();
    const QString amtStr   = dlg.amountText().trimmed();

    if (destAcct.isEmpty() || amtStr.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter account number and amount.");
        return;
    }

    long long amountCents = 0;
    if (!parseAmountToCents(amtStr, amountCents) || amountCents <= 0) {
        QMessageBox::warning(this, "Error", "Invalid amount format (must be positive).");
        return;
    }








    // Discover from/to bucket combos (fallback to checking)
    QString fromSub = "checking";
    QString toSub   = "checking";
    if (auto fromC = dlg.findChild<QComboBox*>("fromBucketCombo")) {
        fromSub = fromC->currentText().toLower();
        if (fromSub != "checking" && fromSub != "savings") fromSub = "checking";
    }
    if (auto toC = dlg.findChild<QComboBox*>("toBucketCombo")) {
        toSub = toC->currentText().toLower();
        if (toSub != "checking" && toSub != "savings") toSub = "checking";
    }

    bool ok = db_transfer(
        m_account.account_number, fromSub.toStdString(),
        destAcct.toStdString(),   toSub.toStdString(),
        amountCents
        );

    if (!ok) {
        QMessageBox::critical(
            this, "Transfer Failed",
            "Transfer could not complete.\n"
            "Possible reasons:\n"
            "- Insufficient funds\n"
            "- Destination account does not exist"
            );
        return;
    }

    refreshAccountDisplay();
    QMessageBox::information(this, "Success", "Transfer completed.");
}

// Transactions
void MainWindow::on_historyButton_clicked()
{
    TransactionsDialog dlg(m_account.account_number, this);
    dlg.exec();
}

// Update account info (name/password)
void MainWindow::on_updateInfoButton_clicked()
{
    DbAccount latest;
    UpdateInfoDialog dlg(m_account, this);
    if (dlg.exec() != QDialog::Accepted) return;

    const QString newName = dlg.newNameText().trimmed();
    const QString newPwd  = dlg.newPinText().trimmed();

    if (!isStrongPassword(newPwd.toStdString())) {
        QMessageBox::warning(this, "Weak password",
                             "Password must be at least 5 characters and include:\n"
                             "• one uppercase letter\n• one lowercase letter\n• one numeric value");
        return; // keep dialog open
    }

    bool ok = db_updateAccount(
        m_account.account_number,
        newName.toStdString(),
        newPwd.toStdString()
        );

    if (!ok) {
        QMessageBox::critical(this, "Error", "Update failed. Cannot change to existing username or password.");
        return;
    }

    refreshAccountDisplay();
    QMessageBox::information(this, "Updated", "Account info updated.");
}

// Logout
void MainWindow::on_logoutButton_clicked()
{
    emit logoutRequested();
    close();
}

// Move funds
void MainWindow::on_moveButton_clicked()
{
    MoveFundsDialog dlg(m_account, this);
    if (dlg.exec() == QDialog::Accepted) {
        refreshAccountDisplay();  // re-fetch checking & savings from DB
        QMessageBox::information(this, "Success", "Funds moved successfully.");
    }
}

// Statement Button
void MainWindow::on_statementButton_clicked()
{
    StatementDialog dlg(m_account.account_number, this);
    dlg.exec();
}


// Close account button
void MainWindow::on_closeAccountButton_clicked()
{
    // Refresh to get latest balances and is_closed
    DbAccount latest;
    if (db_getAccount(m_account.account_number, latest)) {
        m_account = latest;
    }

    if (m_account.is_closed) {
        QMessageBox::information(this, "Already Closed",
                                 "This account is already closed.");
        return;
    }

    if (m_account.checking_balance_cents != 0 || m_account.savings_balance_cents != 0) {
        QMessageBox::warning(this, "Non-zero balance",
                             "Please move/withdraw funds so both Checking and Savings are $0.00 before closing.");
        return;
    }

    const auto ret = QMessageBox::question(
        this, "Confirm Close",
        "Are you sure you want to close this account?\n"
        "You will no longer be able to transact, but history will be kept.",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (ret != QMessageBox::Yes) return;

    if (!db_closeAccount(m_account.account_number)) {
        QMessageBox::critical(this, "Error", "Failed to close the account.");
        return;
    }

    QMessageBox::information(this, "Closed", "Account has been closed.");
    // Log out to prevent further actions
    emit logoutRequested();
    close();
}
