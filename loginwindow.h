#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }
QT_END_NAMESPACE

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    int getUserId() const{return authenticatedUserId;}

private:
    Ui::LoginWindow *ui;
    int authenticatedUserId = -1;

private slots:
    void on_btnLogin_clicked();
    void on_btnRegister_clicked();

};

#endif
