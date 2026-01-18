#include "deleteproduct.h"
#include "ui_deleteproduct.h"
#include <QFile>
#include <QTextStream>
#include <QPushButton>
#include <QMessageBox>

DeleteProduct::DeleteProduct(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeleteProduct)
{
    ui->setupUi(this);

    loadProducts();
    populateTable();

    connect(ui->btn_back, &QPushButton::clicked,
            this, &DeleteProduct::goBack);
}

DeleteProduct::~DeleteProduct()
{
    delete ui;
}

void DeleteProduct::goBack()
{
    this->close();
}

void DeleteProduct::loadProducts()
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

void DeleteProduct::saveProducts()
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

void DeleteProduct::populateTable()
{
    ui->tableWidget->setRowCount(products.size());
    ui->tableWidget->setColumnCount(5);

    QStringList headers = {"Name", "ID", "Price", "Quantity", "Delete"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    for(int i = 0; i < products.size(); i++)
    {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(products[i].name));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(products[i].id));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(products[i].price)));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(products[i].quantity)));

        QPushButton *delBtn = new QPushButton("Delete");
        delBtn->setStyleSheet("background-color:red; color:white; font-weight:bold;");
        ui->tableWidget->setCellWidget(i, 4, delBtn);

        connect(delBtn, &QPushButton::clicked, this, [=](){
            products.removeAt(i);
            saveProducts();
            populateTable();
        });
    }

    ui->tableWidget->resizeColumnsToContents();
}
