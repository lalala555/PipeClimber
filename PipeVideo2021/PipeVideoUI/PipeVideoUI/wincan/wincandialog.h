#ifndef WINCANDIALOG_H
#define WINCANDIALOG_H

#include <QDialog>

namespace Ui {
class WincanDialog;
}

class WincanDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WincanDialog(QString p_serial, int p_baud, QWidget *parent = nullptr);
    ~WincanDialog();
    void GetSerial(QString& p_serial, int& p_baud);
    void HandleRecv(void* p_data, int p_len);

public slots:
    void SlotWincanVXStatus(void *p_data, int p_len);

private slots:
    void on_CloseBtn_clicked();
    void on_MinimizeBtn_clicked();
    void on_OkBtn_clicked(bool checked);

signals:
    void SigWincanVXCtrl(void *p_data, int p_len);
    void SigWincanVXStart(bool p_state, QString p_serial, int p_baud);

private:
    void SearchSerialPort(QString p_serial, int p_baud);

private:
    Ui::WincanDialog *ui;
};

#endif // WINCANDIALOG_H
