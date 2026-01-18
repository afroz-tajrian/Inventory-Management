#ifndef VIEWPRODUCTS_H
#define VIEWPRODUCTS_H

#include <QDialog>
#include <QVector>
#include "product.h"

namespace Ui {
class ViewProducts;
}

class ViewProducts : public QDialog
{
    Q_OBJECT

public:
    explicit ViewProducts(QWidget *parent = nullptr);
    ~ViewProducts();

private slots:
    void goBack();

private:
    Ui::ViewProducts *ui;
    QVector<Product> products;

    void loadProducts();
    void showProducts();
};

#endif // VIEWPRODUCTS_H
