#ifndef SEARCHPRODUCT_H
#define SEARCHPRODUCT_H

#include <QDialog>
#include <QVector>
#include "product.h"

namespace Ui {
class SearchProduct;
}

class SearchProduct : public QDialog
{
    Q_OBJECT

public:
    explicit SearchProduct(QWidget *parent = nullptr);
    ~SearchProduct();

private slots:
    void searchProduct();
    void goBack();

private:
    Ui::SearchProduct *ui;
    QVector<Product> products;

    void loadProducts();
};

#endif // SEARCHPRODUCT_H
