/********************************************************************************
** Form generated from reading UI file 'contactdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONTACTDIALOG_H
#define UI_CONTACTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ContactDialog
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *Name;
    QLineEdit *editName;
    QHBoxLayout *horizontalLayout_2;
    QLabel *Phone;
    QLineEdit *editPhone;
    QHBoxLayout *horizontalLayout_3;
    QLabel *Email;
    QLineEdit *editEmail;
    QHBoxLayout *horizontalLayout_4;
    QLabel *Address;
    QLineEdit *editAddress;
    QPushButton *btnOk;
    QPushButton *btnCancel;

    void setupUi(QDialog *ContactDialog)
    {
        if (ContactDialog->objectName().isEmpty())
            ContactDialog->setObjectName("ContactDialog");
        ContactDialog->resize(586, 407);
        verticalLayout = new QVBoxLayout(ContactDialog);
        verticalLayout->setObjectName("verticalLayout");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        Name = new QLabel(ContactDialog);
        Name->setObjectName("Name");

        horizontalLayout->addWidget(Name);

        editName = new QLineEdit(ContactDialog);
        editName->setObjectName("editName");

        horizontalLayout->addWidget(editName);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 2);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        Phone = new QLabel(ContactDialog);
        Phone->setObjectName("Phone");

        horizontalLayout_2->addWidget(Phone);

        editPhone = new QLineEdit(ContactDialog);
        editPhone->setObjectName("editPhone");

        horizontalLayout_2->addWidget(editPhone);


        gridLayout->addLayout(horizontalLayout_2, 1, 0, 1, 2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        Email = new QLabel(ContactDialog);
        Email->setObjectName("Email");

        horizontalLayout_3->addWidget(Email);

        editEmail = new QLineEdit(ContactDialog);
        editEmail->setObjectName("editEmail");

        horizontalLayout_3->addWidget(editEmail);


        gridLayout->addLayout(horizontalLayout_3, 2, 0, 1, 2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        Address = new QLabel(ContactDialog);
        Address->setObjectName("Address");

        horizontalLayout_4->addWidget(Address);

        editAddress = new QLineEdit(ContactDialog);
        editAddress->setObjectName("editAddress");

        horizontalLayout_4->addWidget(editAddress);


        gridLayout->addLayout(horizontalLayout_4, 3, 0, 1, 2);

        btnOk = new QPushButton(ContactDialog);
        btnOk->setObjectName("btnOk");

        gridLayout->addWidget(btnOk, 4, 0, 1, 1);

        btnCancel = new QPushButton(ContactDialog);
        btnCancel->setObjectName("btnCancel");

        gridLayout->addWidget(btnCancel, 4, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);


        retranslateUi(ContactDialog);

        QMetaObject::connectSlotsByName(ContactDialog);
    } // setupUi

    void retranslateUi(QDialog *ContactDialog)
    {
        ContactDialog->setWindowTitle(QCoreApplication::translate("ContactDialog", "Dialog", nullptr));
        Name->setText(QCoreApplication::translate("ContactDialog", "    \345\247\223\345\220\215\357\274\232", nullptr));
        Phone->setText(QCoreApplication::translate("ContactDialog", "   \346\211\213\346\234\272\345\217\267\357\274\232", nullptr));
        Email->setText(QCoreApplication::translate("ContactDialog", "    \351\202\256\347\256\261\357\274\232", nullptr));
        Address->setText(QCoreApplication::translate("ContactDialog", "   \345\234\260\345\235\200:", nullptr));
        editAddress->setText(QString());
        btnOk->setText(QCoreApplication::translate("ContactDialog", "\345\220\214\346\204\217", nullptr));
        btnCancel->setText(QCoreApplication::translate("ContactDialog", "\346\213\222\347\273\235", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ContactDialog: public Ui_ContactDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONTACTDIALOG_H
