#ifndef BILLING_H
#define BILLING_H

#include <QDialog>

namespace Ui {
class Billing;
}

struct BillItem {
    QString id;
    QString name;
    double price;
    int qty;
    double total;
};

class Billing : public QDialog
{
    Q_OBJECT

public:
    explicit Billing(QWidget *parent = nullptr);
    ~Billing();

private slots:
    void addToBill();
    void confirmBill();
    void goBack();
    void updateBill(); // recalc when VAT/Discount changes

private:
    Ui::Billing *ui;
    QList<BillItem> billItems;

    void loadProducts();
    void updateTable();
    void saveInventory();
    void generateBillText();
    void saveBillFile(const QString &text);
};

#endif // BILLING_H
