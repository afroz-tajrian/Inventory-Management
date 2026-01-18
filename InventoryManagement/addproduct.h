#ifndef ADDPRODUCT_H
#define ADDPRODUCT_H

#include <QDialog>
#include <QVector>
#include "product.h"

namespace Ui {
class AddProduct;
}

class AddProduct : public QDialog
{
    Q_OBJECT

public:
    explicit AddProduct(QWidget *parent = nullptr);
    ~AddProduct();

private slots:
    void addNewProduct();
    void goBack();

private:
    Ui::AddProduct *ui;
    QVector<Product> products;

    void loadProducts();
    void saveProducts();
    void showProducts();
};

#endif // ADDPRODUCT_H
