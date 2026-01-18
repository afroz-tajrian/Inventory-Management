#include "previousbills.h"
#include "ui_previousbills.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>

PreviousBills::PreviousBills(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PreviousBills)
{
    ui->setupUi(this);

    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels({"File Name","Customer","Date","Grand Total"});
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    loadBills();

    connect(ui->btn_back, &QPushButton::clicked,
            this, &PreviousBills::goBack);

    connect(ui->tableWidget, &QTableWidget::cellDoubleClicked,
            this, &PreviousBills::viewBill);
}

PreviousBills::~PreviousBills()
{
    delete ui;
}

void PreviousBills::loadBills()
{
    QDir dir("bills");
    QStringList files = dir.entryList(QDir::Files, QDir::Name); // ascending

    bills.clear();
    ui->tableWidget->setRowCount(0);

    for(QString f: files){
        BillSummary b;
        b.fileName = f;
        parseBillFile("bills/"+f, b);
        bills.append(b);

        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row,0,new QTableWidgetItem(b.fileName));
        ui->tableWidget->setItem(row,1,new QTableWidgetItem(b.customer));
        ui->tableWidget->setItem(row,2,new QTableWidgetItem(b.dateTime));
        ui->tableWidget->setItem(row,3,new QTableWidgetItem(QString::number(b.grandTotal)));
    }

    ui->tableWidget->resizeColumnsToContents();
}

void PreviousBills::parseBillFile(const QString &filePath, BillSummary &summary)
{
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    summary.customer = in.readLine().split(": ").value(1);
    summary.dateTime = in.readLine().split(": ").value(1);
    QString lastLine;
    while(!in.atEnd())
        lastLine = in.readLine(); // last line = Grand Total

    if(lastLine.contains("Grand Total:"))
        summary.grandTotal = lastLine.split(": ").value(1).toDouble();
    else
        summary.grandTotal = 0;

    file.close();
}

void PreviousBills::goBack()
{
    this->close();
}

void PreviousBills::viewBill(int row, int column)
{
    Q_UNUSED(column);
    if(row < 0 || row >= bills.size()) return;

    QString filePath = "bills/" + bills[row].fileName;
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QMessageBox::warning(this,"Error","Cannot open bill!");
        return;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    QMessageBox::information(this,"Bill Details", content);
}
