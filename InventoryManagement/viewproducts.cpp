#include "viewproducts.h"
#include "ui_viewproducts.h"
#include <QFile>
#include <QTextStream>

ViewProducts::ViewProducts(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ViewProducts)
{
    ui->setupUi(this);

    loadProducts();
    showProducts();

    connect(ui->btn_back, &QPushButton::clicked,
            this, &ViewProducts::goBack);
}

ViewProducts::~ViewProducts()
{
    delete ui;
}

void ViewProducts::goBack()
{
    this->close();
}

void ViewProducts::loadProducts()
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

void ViewProducts::showProducts()
{
    ui->tableWidget->setRowCount(products.size());
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels(
        {"Name","ID","Price","Quantity"});

    for(int i=0;i<products.size();i++)
    {
        ui->tableWidget->setItem(i,0,new QTableWidgetItem(products[i].name));
        ui->tableWidget->setItem(i,1,new QTableWidgetItem(products[i].id));
        ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(products[i].price)));
        ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(products[i].quantity)));
    }
}
