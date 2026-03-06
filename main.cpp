#include <QApplication>
#include "loginwindow.h"
#include "DatabaseManager.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    DatabaseManager::instance();

    LoginWindow login;

    if(login.exec() == QDialog::Accepted){

        MainWindow w(login.getUserId());
        // w.show();

        return a.exec();
    }

    return 0;
}
