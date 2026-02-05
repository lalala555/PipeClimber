#include "wincandialog.h"
#include "ui_wincandialog.h"
#include <QtSerialPort/QSerialPortInfo>
#include <QtSerialPort/QSerialPort>
#include "SrodPipeVideoApi.h"
#include "common.h"
#include "warningdialog.h"



int CALLBACK WincanVXCallback(void* pOutParam, int* outLength, void* pUser)
{
    if(pUser == nullptr)
        return -1;
    WincanDialog* obj = (WincanDialog*)pUser;
    obj->HandleRecv(pOutParam, *outLength);
    return 0;
}

WincanDialog::WincanDialog(QString p_serial, int p_baud, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WincanDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/other/wincanVX.qss");
    SearchSerialPort(p_serial, p_baud);
}

WincanDialog::~WincanDialog()
{
    delete ui;
}

void WincanDialog::GetSerial(QString &p_serial, int &p_baud)
{
    p_serial = ui->SerialCBox->currentText();
    p_baud = ui->BaudCBox->currentText().toInt();
}

void WincanDialog::HandleRecv(void *p_data, int p_len)
{
    char* data = new char[p_len];
    memcpy(data, p_data, p_len);
    emit SigWincanVXCtrl((void*)data, p_len);
}

void WincanDialog::SlotWincanVXStatus(void *p_data, int p_len)
{
    SROD_PV_WincanVXStatus(p_data, p_len);
}

void WincanDialog::SearchSerialPort(QString p_serial, int p_baud)
{
    ui->SerialCBox->clear();
    QStringList devs;
    QString dev;
    QList <QSerialPortInfo> SerialPortInfo = QSerialPortInfo::availablePorts();
    foreach (QSerialPortInfo info, SerialPortInfo)
    {
        dev.clear();
        dev = info.portName();
        devs << dev;
    }
    ui->SerialCBox->addItems(devs);
    if(ui->SerialCBox->count() > 0)
    {
        int comidx = ui->SerialCBox->findText(p_serial);
        if(comidx >= 0)
            ui->SerialCBox->setCurrentIndex(comidx);
        else
            ui->SerialCBox->setCurrentIndex(0);
    }
    int comidx = ui->BaudCBox->findText(QString::number(p_baud));
    if(comidx >= 0)
        ui->BaudCBox->setCurrentIndex(comidx);
}

void WincanDialog::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void WincanDialog::on_MinimizeBtn_clicked()
{
    this->setWindowState(Qt::WindowMinimized);
    //parent->setWindowState(Qt::WindowMinimized);
}

void WincanDialog::on_OkBtn_clicked(bool checked)
{
    if(checked == true)
    {
        QString Serial = ui->SerialCBox->currentText();
        int port = ui->BaudCBox->currentText().toUInt();
        if(0 == SROD_PV_InitWincanVX(WincanVXCallback, this, Serial.toStdString().c_str(), port))
        {
            SigWincanVXStart(true, Serial, port);
            ui->OkBtn->setText(tr("断开"));
            return;
        }
        WarningDialog warn(this);
        warn.SetTitle(tr("串口连接"));
        warn.SetBody(tr("此串口已被占用"));
        warn.exec();
    }
    else
    {
        SigWincanVXStart(false, "", 0);
        SROD_PV_UnInitWincanVX();
        ui->OkBtn->setText(tr("连接"));
    }
}
