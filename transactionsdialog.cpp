#include "transactionsdialog.h"
#include "ui_transactionsdialog.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QString>
#include <cmath>   // llabs

TransactionsDialog::TransactionsDialog(const std::string& accountNumber,
                                       QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TransactionsDialog)
{
    ui->setupUi(this);
    setWindowTitle("Recent Transactions");

    // ----- Table setup -----
    ui->tableWidget->setColumnCount(5);
    QStringList headers;
    headers << "Time" << "Type" << "Amount" << "Note" << "Sub-Account";
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    // ----- CSV export -----
    connect(ui->saveCsvButton, &QPushButton::clicked, this, [this]{
        QString path = QFileDialog::getSaveFileName(
            this, "Save Transactions CSV",
            "transactions.csv",
            "CSV Files (*.csv);;All Files (*.*)"
            );
        if (path.isEmpty()) return;

        QFile f(path);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, "Cannot Write",
                                 "Could not open the file for writing.");
            return;
        }
        QTextStream out(&f);

        // header from the table itself (so it always matches)
        QStringList headerCells;
        for (int c = 0; c < ui->tableWidget->columnCount(); ++c) {
            const auto *h = ui->tableWidget->horizontalHeaderItem(c);
            headerCells << (h ? h->text() : "");
        }
        auto esc = [](const QString& s){
            QString t = s;
            t.replace('"', "\"\"");
            if (t.contains(',') || t.contains('"') || t.contains('\n'))
                t = "\"" + t + "\"";
            return t;
        };
        for (int i = 0; i < headerCells.size(); ++i) headerCells[i] = esc(headerCells[i]);
        out << headerCells.join(',') << "\n";

        // rows
        const int rows = ui->tableWidget->rowCount();
        const int cols = ui->tableWidget->columnCount();
        for (int r = 0; r < rows; ++r) {
            QStringList cells;
            for (int c = 0; c < cols; ++c) {
                auto *item = ui->tableWidget->item(r, c);
                cells << esc(item ? item->text() : "");
            }
            out << cells.join(',') << "\n";
        }

        f.close();
        QMessageBox::information(this, "Saved", "Transactions exported to CSV.");
    });

    loadTransactions(accountNumber);
}

TransactionsDialog::~TransactionsDialog()
{
    delete ui;
}

static QString formatCents(long long cents)
{
    const long long absC = llabs(cents);
    const QString dollars = QString::number(absC / 100);
    const QString minor   = QString("%1").arg(absC % 100, 2, 10, QLatin1Char('0'));
    const QString sign    = (cents < 0) ? "-" : "$";
    return sign + dollars + "." + minor;
}

void TransactionsDialog::loadTransactions(const std::string& accountNumber)
{
    // Prefer the DbTxn-based API (includes sub_account)
    std::vector<DbTxn> rows;
    bool ok = db_getRecentTransactions(accountNumber, 50, rows);
    if (!ok) {
        ui->tableWidget->setRowCount(0);
        return;
    }

    ui->tableWidget->setRowCount(static_cast<int>(rows.size()));

    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        const auto& r = rows[i];

        // Time
        ui->tableWidget->setItem(
            i, 0,
            new QTableWidgetItem(QString::fromStdString(r.created_at))
            );

        // Type
        ui->tableWidget->setItem(
            i, 1,
            new QTableWidgetItem(QString::fromStdString(r.type))
            );

        // Amount (signed)
        ui->tableWidget->setItem(
            i, 2,
            new QTableWidgetItem(formatCents(r.amount_cents))
            );

        // Note
        ui->tableWidget->setItem(
            i, 3,
            new QTableWidgetItem(QString::fromStdString(r.note))
            );

        // Sub-Account (checking/savings)
        ui->tableWidget->setItem(
            i, 4,
            new QTableWidgetItem(QString::fromStdString(r.sub_account))
            );
    }

    ui->tableWidget->resizeColumnsToContents();
}
