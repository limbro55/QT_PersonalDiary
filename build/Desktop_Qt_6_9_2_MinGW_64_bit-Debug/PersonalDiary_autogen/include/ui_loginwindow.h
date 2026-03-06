/********************************************************************************
** Form generated from reading UI file 'loginwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWINDOW_H
#define UI_LOGINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QVBoxLayout *vboxLayout;
    QLabel *labelTitle;
    QLineEdit *lineEditUsername;
    QLineEdit *lineEditPassword;
    QPushButton *btnLogin;
    QPushButton *btnRegister;

    void setupUi(QDialog *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(400, 300);
        vboxLayout = new QVBoxLayout(LoginWindow);
        vboxLayout->setObjectName("vboxLayout");
        labelTitle = new QLabel(LoginWindow);
        labelTitle->setObjectName("labelTitle");
        labelTitle->setAlignment(Qt::AlignmentFlag::AlignCenter);

        vboxLayout->addWidget(labelTitle);

        lineEditUsername = new QLineEdit(LoginWindow);
        lineEditUsername->setObjectName("lineEditUsername");

        vboxLayout->addWidget(lineEditUsername);

        lineEditPassword = new QLineEdit(LoginWindow);
        lineEditPassword->setObjectName("lineEditPassword");
        lineEditPassword->setEchoMode(QLineEdit::EchoMode::Password);

        vboxLayout->addWidget(lineEditPassword);

        btnLogin = new QPushButton(LoginWindow);
        btnLogin->setObjectName("btnLogin");

        vboxLayout->addWidget(btnLogin);

        btnRegister = new QPushButton(LoginWindow);
        btnRegister->setObjectName("btnRegister");

        vboxLayout->addWidget(btnRegister);


        retranslateUi(LoginWindow);

        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QDialog *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "Login", nullptr));
        labelTitle->setText(QCoreApplication::translate("LoginWindow", "Diary Application", nullptr));
        lineEditUsername->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Username", nullptr));
        lineEditPassword->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Password", nullptr));
        btnLogin->setText(QCoreApplication::translate("LoginWindow", "Login", nullptr));
        btnRegister->setText(QCoreApplication::translate("LoginWindow", "Register", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWINDOW_H
