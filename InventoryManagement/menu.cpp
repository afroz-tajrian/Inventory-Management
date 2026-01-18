#include "menu.h"
#include "ui_menu.h"
#include "addproduct.h"
#include "viewproducts.h"
#include "searchproduct.h"
#include "updateproduct.h"
#include "deleteproduct.h"
#include "billing.h"
#include "previousbills.h"
#include <QApplication>

Menu::Menu(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Menu)
{
    ui->setupUi(this);

    connect(ui->btn_add, &QPushButton::clicked,
            this, &Menu::openAddProduct);

    connect(ui->btn_view, &QPushButton::clicked,
            this, &Menu::openViewProducts);

    connect(ui->btn_search, &QPushButton::clicked,
            this, &Menu::openSearchProduct);

    connect(ui->btn_update, &QPushButton::clicked,
            this, &Menu::openUpdateProduct);

    connect(ui->btn_delete, &QPushButton::clicked,
            this, &Menu::openDeleteProduct);

    connect(ui->btn_billing, &QPushButton::clicked,
            this, &Menu::openBilling);

    connect(ui->btn_previousBills, &QPushButton::clicked,
            this, &Menu::openPreviousBills);

    connect(ui->btn_exit, &QPushButton::clicked,
            this, &Menu::exitProgram);
}

Menu::~Menu()
{
    delete ui;
}

void Menu::openAddProduct()
{
    AddProduct ap(this);
    ap.exec();
}

void Menu::openViewProducts()
{
    ViewProducts vp(this);
    vp.exec();
}

void Menu::openSearchProduct()
{
    SearchProduct sp(this);
    sp.exec();
}

void Menu::openUpdateProduct()
{
    UpdateProduct up(this);
    up.exec();
}

void Menu::openDeleteProduct()
{
    DeleteProduct dp(this);
    dp.exec();
}

void Menu::openBilling()
{
    Billing bill(this);
    bill.exec();
}

void Menu::openPreviousBills()
{
    PreviousBills pb(this);
    pb.exec();
}

void Menu::exitProgram()
{
    QApplication::quit();
}
