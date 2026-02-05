#include "powerdialog.h"
#include "ui_powerdialog.h"
#include <QtSerialPort/QSerialPortInfo>
#include <QtSerialPort/QSerialPort>
#include "warningdialog.h"
#include "common.h"



PowerDialog::PowerDialog(QString p_cablecar, QString p_car, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PowerDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/other/wincanVX.qss");
    SearchSerialPort();
    ui->CablecarSerialCBox->setCurrentIndex(ui->CablecarSerialCBox->findText(p_cablecar));
    ui->CarSerialCBox->setCurrentIndex(ui->CarSerialCBox->findText(p_car));
}

PowerDialog::~PowerDialog()
{
    delete ui;
}

void PowerDialog::SearchSerialPort()
{
    ui->CablecarSerialCBox->clear();
    ui->CarSerialCBox->clear();
    QStringList devs;
    QString dev;
    QList <QSerialPortInfo> SerialPortInfo = QSerialPortInfo::availablePorts();
    foreach (QSerialPortInfo info, SerialPortInfo)
    {
        dev.clear();
        dev = info.portName();
        devs << dev;
    }
    ui->CablecarSerialCBox->addItems(devs);
    ui->CarSerialCBox->addItems(devs);
}

bool PowerDialog::CheckCom(QString p_com, int baud)
{
    if(p_com.length() < 3)
        return false;

     QSerialPort* serial = new QSerialPort(this);
     serial->setPortName(p_com);
     serial->setBaudRate(baud);
     serial->setStopBits(QSerialPort::OneStop);
     serial->setParity(QSerialPort::NoParity);
     serial->setDataBits(QSerialPort::Data8);
     serial->setFlowControl(QSerialPort::NoFlowControl);
     if(!serial->open(QIODevice::ReadWrite))
     {
         delete serial;
         return false;
     }
     serial->close();
     delete serial;
     return true;
}

void PowerDialog::on_PowerOffBtn_clicked()
{
    emit CarPower(false);
}

void PowerDialog::on_PowerOnBtn_clicked()
{
    emit CarPower(true);
}

void PowerDialog::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void PowerDialog::on_ConnectBtn_clicked()
{
    QString errorMsg;
    WarningDialog warn(this);
    warn.SetTitle(tr("电源"));
    if(ui->CarSerialCBox->currentText() == ui->CablecarSerialCBox->currentText())
    {
        errorMsg = tr("串口号不能相同");
        warn.SetBody(errorMsg);
        warn.exec();
        return;
    }
    emit SigConnect(false, "", "");
    if(!CheckCom(ui->CarSerialCBox->currentText()))
        errorMsg = tr("小车串口号无法打开");
    if(!CheckCom(ui->CablecarSerialCBox->currentText()))
        errorMsg += tr(" 收线车车串口号无法打开");
    if(errorMsg.length() > 0)
    {
        warn.SetBody(errorMsg);
        warn.exec();
        emit SigConnect(true, "", "");
        return;
    }
    emit SigConnect(true, ui->CablecarSerialCBox->currentText(), ui->CarSerialCBox->currentText());
}

