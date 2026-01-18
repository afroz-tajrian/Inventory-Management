#include <QApplication>
#include "startup.h"
#include "login.h"
#include "mainwindow.h"
#include "addproduct.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Startup startup;

    QObject::connect(&startup, &Startup::openLogin, [&](){
        Login *l = new Login();
        l->show();
    });

    QObject::connect(&startup, &Startup::openRegister, [&](){
        MainWindow *w = new MainWindow();
        w->show();
    });

    startup.show();


    return a.exec();
}
