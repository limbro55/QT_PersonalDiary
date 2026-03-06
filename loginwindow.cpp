#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "DatabaseManager.h"
#include "mainwindow.h"
#include <QMessageBox>

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_btnLogin_clicked()
{
    QString username = ui->lineEditUsername->text();
    QString password = ui->lineEditPassword->text();

    int userId = -1;

    if (DatabaseManager::instance().login(username, password, userId)) {
        accept();
        MainWindow *mainWin = new MainWindow(userId); // Передаем ID пользователя
        mainWin->show();
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверный логин или пароль");
    }
}

void LoginWindow::on_btnRegister_clicked()
{
    QString username = ui->lineEditUsername->text();
    QString password = ui->lineEditPassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Заполните все поля");
        return;
    }

    if (DatabaseManager::instance().registerUser(username, password)) {
        QMessageBox::information(this, "Успех", "Пользователь зарегистрирован!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Пользователь уже существует или ошибка БД");
    }
}
