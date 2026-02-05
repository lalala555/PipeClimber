#ifndef POWERDIALOG_H
#define POWERDIALOG_H

#include <QDialog>

namespace Ui {
class PowerDialog;
}

class PowerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PowerDialog(QString p_cablecar, QString p_car, QWidget *parent = nullptr);
    ~PowerDialog();

signals:
    void CarPower(bool p_state);
    void SigConnect(bool p_state, QString p_cablecar, QString p_car);

private:
    void SearchSerialPort();
    bool CheckCom(QString p_com, int baud = 9600);

private slots:
    void on_PowerOffBtn_clicked();
    void on_PowerOnBtn_clicked();
    void on_CloseBtn_clicked();
    void on_ConnectBtn_clicked();

private:
    Ui::PowerDialog *ui;
};

#endif // POWERDIALOG_H
