#include "login.h"
#include "ui_login.h"
#include "mainwindow.h"
#include "menu.h"
#include <QMessageBox>
#include <QSettings>

Login::Login(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Login)
{
    ui->setupUi(this);

    QSettings settings("MyCompany", "InventoryApp");
    savedUser = settings.value("username", "").toString();
    savedPass = settings.value("password", "").toString();

    connect(ui->pushButton_login, &QPushButton::clicked,
            this, &Login::loginUser);

    connect(ui->label_register, &QLabel::linkActivated,
            this, &Login::goToRegister);
}

Login::~Login()
{
    delete ui;
}

void Login::loginUser()
{
    QString u = ui->lineEdit_login_user->text();
    QString p = ui->lineEdit_login_pass->text();

    if(u == savedUser && p == savedPass)
    {
        QMessageBox::information(this, "Success", "Login Successful!");

        Menu *menuWin = new Menu();
        menuWin->show();
        this->hide();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Invalid username or password!");
    }
}

void Login::goToRegister()
{
    MainWindow *regPage = new MainWindow();
    regPage->show();
    this->hide();
}
