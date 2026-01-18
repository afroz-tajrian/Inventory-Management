#include "searchproduct.h"
#include "ui_searchproduct.h"
#include <QFile>
#include <QTextStream>

SearchProduct::SearchProduct(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SearchProduct)
{
    ui->setupUi(this);

    loadProducts();

    connect(ui->btn_search, &QPushButton::clicked,
            this, &SearchProduct::searchProduct);

    connect(ui->btn_back, &QPushButton::clicked,
            this, &SearchProduct::goBack);
}

SearchProduct::~SearchProduct()
{
    delete ui;
}

void SearchProduct::goBack()
{
    this->close();   // Menu auto visible
}

void SearchProduct::loadProducts()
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

void SearchProduct::searchProduct()
{
    QString key = ui->lineEdit_search->text().trimmed();

    ui->textEdit_result->clear();

    if(key.isEmpty())
        return;

    bool found = false;

    for(const Product &p : products)
    {
        if(p.name.compare(key, Qt::CaseInsensitive) == 0 ||
           p.id == key)
        {
            ui->textEdit_result->append(
                "Name: " + p.name +
                "\nID: " + p.id +
                "\nPrice: " + QString::number(p.price) +
                "\nQuantity: " + QString::number(p.quantity) +
                "\n--------------------"
            );
            found = true;
        }
    }

    if(!found)
    {
        ui->textEdit_result->setText("No Search Result Found");
    }
}
