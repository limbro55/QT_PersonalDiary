/********************************************************************************
** Form generated from reading UI file 'EntryDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ENTRYDIALOG_H
#define UI_ENTRYDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_EntryDialog
{
public:
    QVBoxLayout *vboxLayout;
    QDateEdit *dateEdit;
    QComboBox *comboBoxMood;
    QTextEdit *textEditContent;
    QHBoxLayout *buttonLayout;
    QPushButton *btnDelete;
    QPushButton *btnReset;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnSave;
    QPushButton *btnCancel;

    void setupUi(QDialog *EntryDialog)
    {
        if (EntryDialog->objectName().isEmpty())
            EntryDialog->setObjectName("EntryDialog");
        EntryDialog->resize(700, 600);
        vboxLayout = new QVBoxLayout(EntryDialog);
        vboxLayout->setObjectName("vboxLayout");
        dateEdit = new QDateEdit(EntryDialog);
        dateEdit->setObjectName("dateEdit");

        vboxLayout->addWidget(dateEdit);

        comboBoxMood = new QComboBox(EntryDialog);
        comboBoxMood->setObjectName("comboBoxMood");

        vboxLayout->addWidget(comboBoxMood);

        textEditContent = new QTextEdit(EntryDialog);
        textEditContent->setObjectName("textEditContent");

        vboxLayout->addWidget(textEditContent);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        btnDelete = new QPushButton(EntryDialog);
        btnDelete->setObjectName("btnDelete");

        buttonLayout->addWidget(btnDelete);

        btnReset = new QPushButton(EntryDialog);
        btnReset->setObjectName("btnReset");

        buttonLayout->addWidget(btnReset);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(horizontalSpacer);

        btnSave = new QPushButton(EntryDialog);
        btnSave->setObjectName("btnSave");

        buttonLayout->addWidget(btnSave);

        btnCancel = new QPushButton(EntryDialog);
        btnCancel->setObjectName("btnCancel");

        buttonLayout->addWidget(btnCancel);


        vboxLayout->addLayout(buttonLayout);


        retranslateUi(EntryDialog);

        QMetaObject::connectSlotsByName(EntryDialog);
    } // setupUi

    void retranslateUi(QDialog *EntryDialog)
    {
        EntryDialog->setWindowTitle(QCoreApplication::translate("EntryDialog", "Edit Entry", nullptr));
        btnDelete->setText(QCoreApplication::translate("EntryDialog", "Delete", nullptr));
        btnDelete->setStyleSheet(QCoreApplication::translate("EntryDialog", "color: red; font-weight: bold;", nullptr));
        btnReset->setText(QCoreApplication::translate("EntryDialog", "Reset", nullptr));
        btnSave->setText(QCoreApplication::translate("EntryDialog", "Save", nullptr));
        btnCancel->setText(QCoreApplication::translate("EntryDialog", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class EntryDialog: public Ui_EntryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ENTRYDIALOG_H
