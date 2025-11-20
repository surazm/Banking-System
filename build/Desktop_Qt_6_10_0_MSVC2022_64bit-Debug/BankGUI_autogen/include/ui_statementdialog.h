/********************************************************************************
** Form generated from reading UI file 'statementdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATEMENTDIALOG_H
#define UI_STATEMENTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_StatementDialog
{
public:
    QFormLayout *formLayout;
    QDateEdit *monthEdit;
    QPushButton *generateButton;
    QPushButton *saveCsvButton;
    QTableWidget *tableWidget;
    QLabel *openingCheckingLabel;
    QLabel *openingSavingsLabel;

    void setupUi(QDialog *StatementDialog)
    {
        if (StatementDialog->objectName().isEmpty())
            StatementDialog->setObjectName("StatementDialog");
        StatementDialog->resize(649, 360);
        formLayout = new QFormLayout(StatementDialog);
        formLayout->setObjectName("formLayout");
        monthEdit = new QDateEdit(StatementDialog);
        monthEdit->setObjectName("monthEdit");
        monthEdit->setDateTime(QDateTime(QDate(2001, 1, 1), QTime(0, 0, 0)));
        monthEdit->setCalendarPopup(true);
        monthEdit->setCurrentSectionIndex(0);

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, monthEdit);

        generateButton = new QPushButton(StatementDialog);
        generateButton->setObjectName("generateButton");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, generateButton);

        saveCsvButton = new QPushButton(StatementDialog);
        saveCsvButton->setObjectName("saveCsvButton");

        formLayout->setWidget(6, QFormLayout::ItemRole::LabelRole, saveCsvButton);

        tableWidget = new QTableWidget(StatementDialog);
        if (tableWidget->columnCount() < 5)
            tableWidget->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        formLayout->setWidget(4, QFormLayout::ItemRole::SpanningRole, tableWidget);

        openingCheckingLabel = new QLabel(StatementDialog);
        openingCheckingLabel->setObjectName("openingCheckingLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, openingCheckingLabel);

        openingSavingsLabel = new QLabel(StatementDialog);
        openingSavingsLabel->setObjectName("openingSavingsLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, openingSavingsLabel);


        retranslateUi(StatementDialog);

        QMetaObject::connectSlotsByName(StatementDialog);
    } // setupUi

    void retranslateUi(QDialog *StatementDialog)
    {
        StatementDialog->setWindowTitle(QCoreApplication::translate("StatementDialog", "Dialog", nullptr));
        monthEdit->setDisplayFormat(QCoreApplication::translate("StatementDialog", "MMMM yyyy", nullptr));
        generateButton->setText(QCoreApplication::translate("StatementDialog", "Generate", nullptr));
        saveCsvButton->setText(QCoreApplication::translate("StatementDialog", "Download CSV", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("StatementDialog", "Time", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("StatementDialog", "Account", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("StatementDialog", "Type", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("StatementDialog", "Amount", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("StatementDialog", "Note", nullptr));
        openingCheckingLabel->setText(QCoreApplication::translate("StatementDialog", "Opening Chequing: $0.00", nullptr));
        openingSavingsLabel->setText(QCoreApplication::translate("StatementDialog", "Opening Savings: $0.00", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StatementDialog: public Ui_StatementDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATEMENTDIALOG_H
