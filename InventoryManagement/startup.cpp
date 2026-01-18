#include "startup.h"
#include <QPushButton>
#include <QLabel>

Startup::Startup(QWidget *parent) : QWidget(parent)
{
    this->setFixedSize(300,150);
    this->setWindowTitle("Welcome");

    QLabel *lbl = new QLabel("Choose Action", this);
    lbl->setGeometry(100, 20, 120, 30);

    QPushButton *btnLogin = new QPushButton("Login", this);
    btnLogin->setGeometry(50,70,80,30);

    QPushButton *btnRegister = new QPushButton("Register", this);
    btnRegister->setGeometry(150,70,80,30);

    connect(btnLogin, &QPushButton::clicked, this, [=](){
        emit openLogin();
        this->close();
    });

    connect(btnRegister, &QPushButton::clicked, this, [=](){
        emit openRegister();
        this->close();
    });
}
