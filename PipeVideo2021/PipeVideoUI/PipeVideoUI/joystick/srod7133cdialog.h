#ifndef SROD7133CDIALOG_H
#define SROD7133CDIALOG_H

#include <QDialog>
#include <QtSerialPort/QSerialPortInfo>
#include <QtSerialPort/QSerialPort>

namespace Ui {
class Srod7133cDialog;
}

class Srod7133cDialog : public QDialog
{
    Q_OBJECT

public:
    explicit Srod7133cDialog(QWidget *parent = nullptr);
    ~Srod7133cDialog();
    void GetSerialInfo(QString& p_serail, int& p_baud);
    void SetSerialInfo(QString p_serail, int p_baud);

//public slots:
//    void SlotReadSerialData();

private slots:
    void on_TestBtn_clicked(bool checked);
    void on_SearchBtn_clicked();
    void on_CloseBtn_clicked();
    void on_CancelBtn_clicked();
    void on_SaveBtn_clicked();

//    void on_initBtn_clicked();
//    void on_uninitBtn_clicked();
//    void on_startBtn_pressed();
//    void on_stopBtn_pressed();

//signals:
//    void SigJoystickCmd(int p_type, QByteArray p_data);
    void on_ComCBox_currentTextChanged(const QString &arg1);

signals:
    void SigConnectSerial(int p_type, QString p_str, int p_baud);

//private:
//    void HandleRecv();

private:
    Ui::Srod7133cDialog *ui;

    QString m_SerialPort;
    int m_Baud;
//    QSerialPort* m_Serial;
//    QByteArray m_DataBuf;
};

#endif // SROD7133CDIALOG_H
