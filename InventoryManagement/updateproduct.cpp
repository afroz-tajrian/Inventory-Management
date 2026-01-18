#include "updateproduct.h"
#include "ui_updateproduct.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

UpdateProduct::UpdateProduct(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UpdateProduct)
{
    ui->setupUi(this);

    loadProducts();

    ui->listWidget->clear();
    for(const Product &p : products)
    {
        ui->listWidget->addItem(
            p.name + " | ID: " + p.id +
            " | Price: " + QString::number(p.price) +
            " | Qty: " + QString::number(p.quantity)
        );
    }

    connect(ui->listWidget, &QListWidget::currentRowChanged,
            this, &UpdateProduct::loadToForm);

    connect(ui->btn_update, &QPushButton::clicked,
            this, &UpdateProduct::updateProduct);

    connect(ui->btn_back, &QPushButton::clicked,
            this, &UpdateProduct::goBack);
}

UpdateProduct::~UpdateProduct()
{
    delete ui;
}

void UpdateProduct::goBack()
{
    this->close();
}

void UpdateProduct::loadProducts()
{
    QFile file("products.txt");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    products.clear();

    while(!in.atEnd())
    {
        QStringList d = in.readLine().split(",");
        if(d.size() == 4)
        {
            Product p;
            p.name = d[0];
            p.id = d[1];
            p.price = d[2].toDouble();
            p.quantity = d[3].toInt();
            products.append(p);
        }
    }
    file.close();
}

void UpdateProduct::saveProducts()
{
    QFile file("products.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    for(const Product &p : products)
    {
        out << p.name << ","
            << p.id << ","
            << p.price << ","
            << p.quantity << "\n";
    }
    file.close();
}

void UpdateProduct::loadToForm(int row)
{
    if(row < 0 || row >= products.size())
        return;

    currentIndex = row;

    ui->lineEdit_name->setText(products[row].name);
    ui->lineEdit_id->setText(products[row].id);
    ui->lineEdit_price->setText(QString::number(products[row].price));
    ui->lineEdit_quantity->setText(QString::number(products[row].quantity));
}

void UpdateProduct::updateProduct()
{
    if(currentIndex < 0)
        return;

    products[currentIndex].name = ui->lineEdit_name->text();
    products[currentIndex].id = ui->lineEdit_id->text();
    products[currentIndex].price = ui->lineEdit_price->text().toDouble();
    products[currentIndex].quantity = ui->lineEdit_quantity->text().toInt();

    saveProducts();

    QMessageBox::information(this, "Success", "Product updated successfully!");
    this->close();
}
