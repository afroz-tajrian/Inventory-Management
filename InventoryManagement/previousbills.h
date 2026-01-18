#ifndef PREVIOUSBILLS_H
#define PREVIOUSBILLS_H

#include <QDialog>
#include <QVector>

namespace Ui {
class PreviousBills;
}

struct BillSummary {
    QString fileName;
    QString customer;
    QString dateTime;
    double grandTotal;
};

class PreviousBills : public QDialog
{
    Q_OBJECT

public:
    explicit PreviousBills(QWidget *parent = nullptr);
    ~PreviousBills();

private slots:
    void goBack();
    void viewBill(int row, int column);

private:
    Ui::PreviousBills *ui;
    QVector<BillSummary> bills;

    void loadBills();
    void parseBillFile(const QString &filePath, BillSummary &summary);
};

#endif // PREVIOUSBILLS_H
