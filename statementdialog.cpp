#include "statementdialog.h"
#include "ui_statementdialog.h"
#include <QDate>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>

StatementDialog::StatementDialog(const std::string& accountNumber, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::StatementDialog),
    m_account(accountNumber)
{
    ui->setupUi(this);

    // Table headers
    ui->tableWidget->setColumnCount(5);
    ui->tableWidget->setHorizontalHeaderLabels(
        QStringList() << "Time" << "Bucket" << "Type" << "Amount" << "Note");
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    // Default to current month
    ui->monthEdit->setDate(QDate::currentDate());
    ui->openingCheckingLabel->setText("Opening Checking: $0.00");
    ui->openingSavingsLabel->setText("Opening Savings: $0.00");

    // Wire buttons (if not using auto-connect)
    connect(ui->generateButton, &QPushButton::clicked,
            this, &StatementDialog::on_generateButton_clicked);
    connect(ui->saveCsvButton,  &QPushButton::clicked,
            this, &StatementDialog::on_saveCsvButton_clicked);
}

StatementDialog::~StatementDialog()
{
    delete ui;
}

QString StatementDialog::money(int64_t cents)
{
    const long long d = cents / 100;
    const int c = static_cast<int>(std::llabs(cents % 100));
    QString q = QString("$%1.%2").arg(d).arg(c, 2, 10, QLatin1Char('0'));
    return q;
}

void StatementDialog::on_generateButton_clicked()
{
    const QDate d = ui->monthEdit->date();
    DbMonthlyStatement st;
    if (!db_getMonthlyStatement(m_account, d.year(), d.month(), st)) {
        QMessageBox::warning(this, "Error", "Failed to load statement.");
        return;
    }

    m_last = st; // keep for CSV
    ui->openingCheckingLabel->setText(
        QString("Opening Checking: %1").arg(money(st.opening_checking_cents)));
    ui->openingSavingsLabel->setText(
        QString("Opening Savings: %1").arg(money(st.opening_savings_cents)));

    fillTable(st);
}

void StatementDialog::fillTable(const DbMonthlyStatement& st)
{
    ui->tableWidget->setRowCount(static_cast<int>(st.rows.size()));

    for (int i = 0; i < static_cast<int>(st.rows.size()); ++i) {
        const auto& r = st.rows[i];

        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(r.ts)));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(r.sub_account)));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(r.type)));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(money(r.amount_cents)));
        ui->tableWidget->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(r.note)));
    }

    ui->tableWidget->resizeColumnsToContents();
}

void StatementDialog::on_saveCsvButton_clicked()
{
    if (m_last.rows.empty()) {
        QMessageBox::information(this, "No Data", "Generate a statement first.");
        return;
    }

    QString path = QFileDialog::getSaveFileName(
        this, "Save Statement CSV", "statement.csv",
        "CSV Files (*.csv);;All Files (*.*)");
    if (path.isEmpty()) return;

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Cannot Write", "Could not open file for writing.");
        return;
    }

    QTextStream out(&f);
    out << "Opening Chequing," << money(m_last.opening_checking_cents) << "\n";
    out << "Opening Savings,"  << money(m_last.opening_savings_cents)  << "\n\n";
    out << "Time,Account Type,Type,Amount,Note\n";

    auto esc = [](const QString& s){
        QString t = s; t.replace('"', "\"\"");
        if (t.contains(',') || t.contains('"') || t.contains('\n')) t = "\"" + t + "\"";
        return t;
    };

    for (const auto& r : m_last.rows) {
        out << esc(QString::fromStdString(r.ts)) << ","
            << esc(QString::fromStdString(r.sub_account)) << ","
            << esc(QString::fromStdString(r.type)) << ","
            << esc(money(r.amount_cents)) << ","
            << esc(QString::fromStdString(r.note)) << "\n";
    }

    f.close();
    QMessageBox::information(this, "Saved", "Statement exported to CSV.");
}
