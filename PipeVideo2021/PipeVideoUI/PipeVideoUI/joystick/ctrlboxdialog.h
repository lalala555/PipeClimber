#ifndef CTRLBOXDIALOG_H
#define CTRLBOXDIALOG_H

#include <QDialog>
#include <QtSerialPort/QSerialPortInfo>
#include <QtSerialPort/QSerialPort>

namespace Ui {
class CtrlBoxDialog;
}

class CtrlBoxDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CtrlBoxDialog(QWidget *parent = nullptr);
    ~CtrlBoxDialog();
    void GetSerialInfo(QString& p_serail, int& p_baud);
    void SetSerialInfo(QString p_serail, int p_baud, int p_index);

private slots:
    void on_ChannelBtn_clicked();
    void on_SearchBtn_clicked();
    void on_TestBtn_clicked(bool checked);

    void on_CancelBtn_clicked();

    void on_SaveBtn_clicked();

    void on_CloseBtn_clicked();

    void on_ComCBox_currentTextChanged(const QString &arg1);

signals:
    void SigChangeChannel(int p_channel);
    void SigConnectSerial(int p_type, QString p_str, int p_baud);

private:
    Ui::CtrlBoxDialog *ui;
    QString m_SerialPort;
    int m_Baud;
};

#endif // CTRLBOXDIALOG_H
