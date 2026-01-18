#ifndef MENU_H
#define MENU_H

#include <QMainWindow>

namespace Ui {
class Menu;
}

class Menu : public QMainWindow
{
    Q_OBJECT

public:
    explicit Menu(QWidget *parent = nullptr);
    ~Menu();

private slots:
    void openAddProduct();
    void openViewProducts();
    void openSearchProduct();
    void openUpdateProduct();
    void openDeleteProduct();
    void openBilling();
    void openPreviousBills();
    void exitProgram();

private:
    Ui::Menu *ui;
};

#endif // MENU_H
