#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Show current time
    QString currentTime = QDateTime::currentDateTime().toString("dd MMM yyyy hh:mm:ss");
    ui->lblTime->setText("Time: " + currentTime);

    //Table setup
    ui->tableVehicles->setColumnCount(6);
    QStringList headers;
    headers << "Owner Name" << "Vehicle No" << "Slot No" << "Type" << "In Time" << "Out Time";
    ui->tableVehicles->setHorizontalHeaderLabels(headers);
    ui->tableVehicles->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 🔗 Manual Signal-Slot connections
    connect(ui->btnPark, &QPushButton::clicked, this, &MainWindow::on_btnPark_clicked);
    connect(ui->btnUnpark, &QPushButton::clicked, this, &MainWindow::on_btnUnpark_clicked);
    connect(ui->btnSearch, &QPushButton::clicked, this, &MainWindow::on_btnSearch_clicked);
    connect(ui->btnStatus, &QPushButton::clicked, this, &MainWindow::on_btnStatus_clicked);
    connect(ui->btnUndo, &QPushButton::clicked, this, &MainWindow::on_btnUndo_clicked);
    connect(ui->btnExit, &QPushButton::clicked, this, &MainWindow::on_btnExit_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnPark_clicked()
{
    QString owner = ui->lineOwner->text();
    QString vehicle = ui->lineEdit->text();
    QString slot = ui->lineSlot->text();
    QString type = ui->comboVehicleType->currentText();
    QString inTime = QDateTime::currentDateTime().toString("hh:mm:ss");

    if (owner.isEmpty() || vehicle.isEmpty() || slot.isEmpty()) {
        ui->textEdit->setText("⚠️ Please fill all fields before parking.");
        return;
    }

    ui->textEdit->setText("✅ Vehicle " + vehicle + " parked by " + owner + " at slot " + slot + ".");
    parkVehicle(owner, vehicle, slot, type, inTime);

    ui->lineOwner->clear();
    ui->lineEdit->clear();
    ui->lineSlot->clear();
    ui->comboVehicleType->setCurrentIndex(0);
}

void MainWindow::parkVehicle(const QString &owner, const QString &vehicle, const QString &slot, const QString &type, const QString &inTime)
{
    int row = ui->tableVehicles->rowCount();
    ui->tableVehicles->insertRow(row);
    ui->tableVehicles->setItem(row, 0, new QTableWidgetItem(owner));
    ui->tableVehicles->setItem(row, 1, new QTableWidgetItem(vehicle));
    ui->tableVehicles->setItem(row, 2, new QTableWidgetItem(slot));
    ui->tableVehicles->setItem(row, 3, new QTableWidgetItem(type));
    ui->tableVehicles->setItem(row, 4, new QTableWidgetItem(inTime));
    ui->tableVehicles->setItem(row, 5, new QTableWidgetItem("--"));

    historyStack.append({owner, vehicle, slot, type, inTime});
}

void MainWindow::on_btnUnpark_clicked()
{
    int row = ui->tableVehicles->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Unpark Error", "Please select a row to unpark.");
        return;
    }

    QString outTime = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->tableVehicles->setItem(row, 5, new QTableWidgetItem(outTime));
    ui->textEdit->setText("🚗 Vehicle at row " + QString::number(row + 1) + " unparked at " + outTime);
}

void MainWindow::on_btnSearch_clicked()
{
    QString searchVehicle = QInputDialog::getText(this, "Search", "Enter Vehicle No:");
    if (searchVehicle.isEmpty()) return;

    for (int row = 0; row < ui->tableVehicles->rowCount(); ++row) {
        if (ui->tableVehicles->item(row, 1)->text() == searchVehicle) {
            ui->textEdit->setText("🔍 Vehicle found:\nOwner: " + ui->tableVehicles->item(row, 0)->text() +
                                  "\nSlot: " + ui->tableVehicles->item(row, 2)->text() +
                                  "\nType: " + ui->tableVehicles->item(row, 3)->text() +
                                  "\nIn: " + ui->tableVehicles->item(row, 4)->text() +
                                  "\nOut: " + ui->tableVehicles->item(row, 5)->text());
            return;
        }
    }
    ui->textEdit->setText("🚫 Vehicle not found.");
}

void MainWindow::on_btnStatus_clicked()
{
    int count = ui->tableVehicles->rowCount();
    ui->textEdit->setText("📊 Total parked records: " + QString::number(count));
}

void MainWindow::on_btnUndo_clicked()
{
    if (ui->tableVehicles->rowCount() == 0 || historyStack.isEmpty()) {
        QMessageBox::information(this, "Undo", "No action to undo.");
        return;
    }

    int lastRow = ui->tableVehicles->rowCount() - 1;
    ui->tableVehicles->removeRow(lastRow);
    ui->textEdit->setText("↩️ Last parked vehicle removed.");
    historyStack.removeLast();
}

void MainWindow::on_btnExit_clicked()
{
    QApplication::quit();
}
