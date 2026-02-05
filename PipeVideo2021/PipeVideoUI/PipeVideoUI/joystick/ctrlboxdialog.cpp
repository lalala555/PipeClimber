#include "ctrlboxdialog.h"
#include "ui_ctrlboxdialog.h"
#include "warningdialog.h"
#include <common.h>

CtrlBoxDialog::CtrlBoxDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CtrlBoxDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/other/ctrlBox.qss");
    on_SearchBtn_clicked();
    m_SerialPort = "";
    m_Baud = 0;
}

CtrlBoxDialog::~CtrlBoxDialog()
{
    delete ui;
}

void CtrlBoxDialog::GetSerialInfo(QString &p_serail, int &p_baud)
{
    p_serail = m_SerialPort;
    p_baud = m_Baud;
}

void CtrlBoxDialog::SetSerialInfo(QString p_serail, int p_baud,int p_index)
{
    int baudidx = 0;
    switch(p_baud)
    {
    case 9600:
        baudidx = 0;
        break;
    case 14400:
        baudidx = 1;
        break;
    case 19200:
        baudidx = 2;
        break;
    case 28800:
        baudidx = 3;
        break;
    case 38400:
        baudidx = 4;
        break;
    case 57600:
        baudidx = 5;
        break;
    case 115200:
        baudidx = 6;
        break;
    case 230400:
        baudidx = 7;
        break;
    default:
        break;
    }
    ui->BaudrateCBox->setCurrentIndex(baudidx);
    int comidx = ui->ComCBox->findText(p_serail);
    if(comidx >= 0)
        ui->ComCBox->setCurrentIndex(comidx);
  if(p_index >=0)
     ui->ChannelCBox->setCurrentIndex(p_index);
}

void CtrlBoxDialog::on_ChannelBtn_clicked()
{
    int channel = ui->ChannelCBox->currentIndex() + 1;
    emit SigChangeChannel(channel);
}

void CtrlBoxDialog::on_SearchBtn_clicked()
{
    ui->ComCBox->clear();
    QStringList devs;
    QString dev;
    QList <QSerialPortInfo> SerialPortInfo = QSerialPortInfo::availablePorts();
    foreach (QSerialPortInfo info, SerialPortInfo)
    {
        dev.clear();
        dev = info.portName();
        devs << dev;
    }
    ui->ComCBox->addItems(devs);
    if(ui->ComCBox->count() > 0)
        ui->ComCBox->setCurrentIndex(0);
}

void CtrlBoxDialog::on_TestBtn_clicked(bool checked)
{
    if(checked)
    {
        QSerialPort* serial = new QSerialPort(this);
        serial->setPortName(ui->ComCBox->currentText());
        serial->setBaudRate(ui->BaudrateCBox->currentText().toInt());
        serial->setStopBits(QSerialPort::OneStop);
        serial->setParity(QSerialPort::NoParity);
        serial->setDataBits(QSerialPort::Data8);
        serial->setFlowControl(QSerialPort::NoFlowControl);
        if(!serial->open(QIODevice::ReadWrite))
        {
            WarningDialog warn(this);
            warn.SetTitle(tr("串口连接"));
            warn.SetBody(tr("此串口已被占用"));
            warn.exec();
            ui->TestBtn->setChecked(false);
            delete serial;
            serial = nullptr;
            return;
        }
         serial->close();
        emit SigConnectSerial(3, ui->ComCBox->currentText(), ui->BaudrateCBox->currentText().toUInt());   
        delete serial;
        serial = nullptr;
    }
    else
    {

    }

}

void CtrlBoxDialog::on_CancelBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void CtrlBoxDialog::on_SaveBtn_clicked()
{
    m_SerialPort = ui->ComCBox->currentText();
    m_Baud = ui->BaudrateCBox->currentText().toUInt();
    done(QDialog::Accepted);
    close();
}

void CtrlBoxDialog::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void CtrlBoxDialog::on_ComCBox_currentTextChanged(const QString &arg1)
{
    ui->TestBtn->setChecked(false);
}
