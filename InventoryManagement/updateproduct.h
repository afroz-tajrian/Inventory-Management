#ifndef UPDATEPRODUCT_H
#define UPDATEPRODUCT_H

#include <QDialog>
#include <QVector>
#include "product.h"

namespace Ui {
class UpdateProduct;
}

class UpdateProduct : public QDialog
{
    Q_OBJECT

public:
    explicit UpdateProduct(QWidget *parent = nullptr);
    ~UpdateProduct();

private slots:
    void loadToForm(int row);
    void updateProduct();
    void goBack();

private:
    Ui::UpdateProduct *ui;
    QVector<Product> products;
    int currentIndex = -1;

    void loadProducts();
    void saveProducts();
};

#endif // UPDATEPRODUCT_H
