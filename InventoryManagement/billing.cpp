#include "billing.h"
#include "ui_billing.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDateTime>
#include <QDir>

Billing::Billing(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Billing)
{
    ui->setupUi(this);

    ui->label_datetime->setText(QDateTime::currentDateTime().toString());

    connect(ui->btn_add, &QPushButton::clicked, this, &Billing::addToBill);

    connect(ui->btn_confirm, &QPushButton::clicked, this, &Billing::confirmBill);

    connect(ui->btn_back, &QPushButton::clicked, this, &Billing::goBack);

    connect(ui->spin_discount, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [=](){ updateBill(); });

    connect(ui->spin_vat, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [=](){ updateBill(); });

    loadProducts();
    updateBill();
}

Billing::~Billing()
{
    delete ui;
}

void Billing::loadProducts()
{
    QFile file("products.txt");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    ui->combo_product->clear();

    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList p = line.split(",");
        if(p.size() >= 4)
            ui->combo_product->addItem(p[0]);
    }
    file.close();
}

void Billing::addToBill()
{
    QString pid = ui->combo_product->currentText();
    int qty = ui->spin_qty->value();

    QFile file("products.txt");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    QStringList allLines;
    bool found = false;

    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList p = line.split(",");
        if(p.size() < 4) continue;

        if(p[0] == pid){
            int stock = p[3].toInt();
            if(qty > stock){
                QMessageBox::warning(this,"Error","Not enough stock!");
                return;
            }


            BillItem item;
            item.id = p[0];
            item.name = p[1];
            item.price = p[2].toDouble();
            item.qty = qty;
            item.total = item.price * qty;
            billItems.append(item);

            p[3] = QString::number(stock - qty);
            line = p.join(",");
            found = true;
        }
        allLines << line;
    }
    file.close();

    if(!found){
        QMessageBox::warning(this,"Error","Product not found!");
        return;
    }


    file.open(QIODevice::WriteOnly | QIODevice::Text);
    QTextStream out(&file);
    for(QString l: allLines) out << l << "\n";
    file.close();

    updateBill();
}


void Billing::updateBill()
{
    ui->table->setRowCount(billItems.size());
    double subtotal = 0;

    for(int i=0; i<billItems.size(); i++){
        auto b = billItems[i];
        subtotal += b.total;

        ui->table->setItem(i,0,new QTableWidgetItem(b.id));
        ui->table->setItem(i,1,new QTableWidgetItem(b.name));
        ui->table->setItem(i,2,new QTableWidgetItem(QString::number(b.qty)));
        ui->table->setItem(i,3,new QTableWidgetItem(QString::number(b.total)));
    }

    double discount = ui->spin_discount->value(); // %
    double vat = ui->spin_vat->value(); // %

    double discAmt = subtotal * discount / 100.0;
    double vatAmt = (subtotal - discAmt) * vat / 100.0;
    double grandTotal = subtotal - discAmt + vatAmt;

    ui->label_sub->setText(QString::number(subtotal));
    ui->label_total->setText(QString::number(grandTotal));

    generateBillText();
}


void Billing::generateBillText()
{
    QString billText;
    billText += "Customer: " + ui->line_customer->text() + "\n";
    billText += "Date: " + QDateTime::currentDateTime().toString() + "\n\n";

    double subtotal = 0;
    for(auto b: billItems){
        billText += b.name + " x " + QString::number(b.qty) +
                    " = " + QString::number(b.total) + "\n";
        subtotal += b.total;
    }

    double discount = ui->spin_discount->value();
    double vat = ui->spin_vat->value();

    double discAmt = subtotal * discount / 100.0;
    double vatAmt = (subtotal - discAmt) * vat / 100.0;
    double grandTotal = subtotal - discAmt + vatAmt;

    billText += "\nSubtotal: " + QString::number(subtotal);
    billText += "\nDiscount(" + QString::number(discount) + "%): -" + QString::number(discAmt);
    billText += "\nVAT(" + QString::number(vat) + "%): +" + QString::number(vatAmt);
    billText += "\nGrand Total: " + QString::number(grandTotal);

    ui->text_bill->setPlainText(billText);
}

void Billing::confirmBill()
{
    if(billItems.isEmpty()){
        QMessageBox::warning(this,"Error","No items in bill!");
        return;
    }

    QDir().mkdir("bills");

    QString fname = "bills/" +
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".txt";

    QFile file(fname);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QMessageBox::warning(this,"Error","Cannot save bill!");
        return;
    }

    QTextStream out(&file);
    out << ui->text_bill->toPlainText();
    file.close();

    QMessageBox::information(this,"Done","Bill Generated & Saved!");

    billItems.clear();
    ui->table->clearContents();
    ui->text_bill->clear();
}

void Billing::goBack()
{
    this->close();
}
