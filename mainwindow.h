#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDateTime>
#include <QList>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnPark_clicked();
    void on_btnUnpark_clicked();
    void on_btnSearch_clicked();
    void on_btnStatus_clicked();
    void on_btnUndo_clicked();
    void on_btnExit_clicked();

private:
    Ui::MainWindow *ui;
    QList<QList<QString>> historyStack;

    void parkVehicle(const QString &owner, const QString &vehicle, const QString &slot, const QString &type, const QString &inTime);
    void unparkVehicle();
};

#endif // MAINWINDOW_H
