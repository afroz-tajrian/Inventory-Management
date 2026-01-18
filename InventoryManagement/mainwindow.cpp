#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "login.h"
#include <QMessageBox>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->label_pass_error->hide();
    ui->label_confirm_error->hide();

    connect(ui->pushButton_register, &QPushButton::clicked,
            this, &MainWindow::registration);

    connect(ui->label_login, &QLabel::linkActivated,
            this, &MainWindow::goToLogin);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::registration()
{
    QString name = ui->lineEdit_name->text();
    QString email = ui->lineEdit_email->text();
    QString username = ui->lineEdit_username->text();
    QString password = ui->lineEdit_password->text();
    QString confirm = ui->lineEdit_confirm->text();

    ui->label_pass_error->hide();
    ui->label_confirm_error->hide();

    if(name.isEmpty() || email.isEmpty() || username.isEmpty() || password.isEmpty() || confirm.isEmpty())
    {
        QMessageBox::warning(this, "Error","Please fill in all fields!");
        return;
    }

    if(password.length() < 8){
        ui->label_pass_error->setText("Minimum 8 characters!");
        ui->label_pass_error->show();
        return;
    }

    if(password != confirm){
        ui->label_confirm_error->setText("Password didn't match!");
        ui->label_confirm_error->show();
        return;
    }

    // Save user permanently
    QSettings settings("MyCompany", "InventoryApp");
    settings.setValue("username", username);
    settings.setValue("password", password);

    QMessageBox::information(this, "Success","Registration Successful!");

    // Open Login
    Login *loginPage = new Login();
    loginPage->show();
    this->hide();
}

void MainWindow::goToLogin()
{
    Login *loginPage = new Login();
    loginPage->show();
    this->hide();
}
