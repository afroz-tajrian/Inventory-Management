#ifndef DELETEPRODUCT_H
#define DELETEPRODUCT_H

#include <QDialog>
#include <QVector>
#include "product.h"

namespace Ui {
class DeleteProduct;
}

class DeleteProduct : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteProduct(QWidget *parent = nullptr);
    ~DeleteProduct();

private slots:
    void goBack();

private:
    Ui::DeleteProduct *ui;
    QVector<Product> products;

    void loadProducts();
    void saveProducts();
    void populateTable();
};

#endif // DELETEPRODUCT_H
