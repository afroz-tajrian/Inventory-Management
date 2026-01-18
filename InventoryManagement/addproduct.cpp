#include "addproduct.h"
#include "ui_addproduct.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

AddProduct::AddProduct(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddProduct)
{
    ui->setupUi(this);

    loadProducts();
    showProducts();

    connect(ui->pushButton_add, &QPushButton::clicked,
            this, &AddProduct::addNewProduct);

    connect(ui->btn_back, &QPushButton::clicked,
            this, &AddProduct::goBack);
}

AddProduct::~AddProduct()
{
    delete ui;
}

void AddProduct::goBack()
{
    this->close();   // Menu auto show হবে
}

void AddProduct::loadProducts()
{
    QFile file("products.txt");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    products.clear();

    while(!in.atEnd())
    {
        QStringList data = in.readLine().split(",");
        if(data.size() == 4)
        {
            Product p;
            p.name = data[0];
            p.id = data[1];
            p.price = data[2].toDouble();
            p.quantity = data[3].toInt();
            products.append(p);
        }
    }
    file.close();
}

void AddProduct::saveProducts()
{
    QFile file("products.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    for(const Product &p : products)
    {
        out << p.name << "," << p.id << ","
            << p.price << "," << p.quantity << "\n";
    }
    file.close();
}

void AddProduct::showProducts()
{
    ui->textEdit_products->clear();
    for(const Product &p : products)
    {
        ui->textEdit_products->append(
            "Name: " + p.name +
            " | ID: " + p.id +
            " | Price: " + QString::number(p.price) +
            " | Qty: " + QString::number(p.quantity)
        );
    }
}

void AddProduct::addNewProduct()
{
    Product p;
    p.name = ui->lineEdit_name->text();
    p.id = ui->lineEdit_id->text();
    p.price = ui->lineEdit_price->text().toDouble();
    p.quantity = ui->lineEdit_quantity->text().toInt();

    if(p.name.isEmpty() || p.id.isEmpty())
    {
        QMessageBox::warning(this,"Error","Name & ID required");
        return;
    }

    products.append(p);
    saveProducts();
    showProducts();

    ui->lineEdit_name->clear();
    ui->lineEdit_id->clear();
    ui->lineEdit_price->clear();
    ui->lineEdit_quantity->clear();

    QMessageBox::information(this,"Success","Product added!");
}
