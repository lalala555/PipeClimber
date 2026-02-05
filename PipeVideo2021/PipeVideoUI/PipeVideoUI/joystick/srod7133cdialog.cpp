#include "srod7133cdialog.h"
#include "ui_srod7133cdialog.h"
#include <QtDebug>
#include "SrodDeviceDefine.pb.h"
#include "warningdialog.h"
#include <common.h>



Srod7133cDialog::Srod7133cDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Srod7133cDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/other/7133Cjoystick.qss");
    //m_Serial = nullptr;
    on_SearchBtn_clicked();
}

Srod7133cDialog::~Srod7133cDialog()
{
    delete ui;
}

void Srod7133cDialog::GetSerialInfo(QString &p_serail, int &p_baud)
{
    p_serail = m_SerialPort;
    p_baud = m_Baud;
}

void Srod7133cDialog::SetSerialInfo(QString p_serail, int p_baud)
{
    int baudidx = 6;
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
}

void Srod7133cDialog::on_TestBtn_clicked(bool checked)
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
        emit SigConnectSerial(1, ui->ComCBox->currentText(), ui->BaudrateCBox->currentText().toUInt());
        delete serial;
        serial = nullptr;
    }
    else
    {

    }

}

void Srod7133cDialog::on_SearchBtn_clicked()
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

void Srod7133cDialog::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void Srod7133cDialog::on_CancelBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void Srod7133cDialog::on_SaveBtn_clicked()
{
    m_SerialPort = ui->ComCBox->currentText();
    m_Baud = ui->BaudrateCBox->currentText().toUInt();
    done(QDialog::Accepted);
    close();
}

//void Srod7133cDialog::on_initBtn_clicked()
//{
//    if(m_Serial != nullptr)
//        return;
//    m_Serial = new QSerialPort(this);
//    m_Serial->setPortName(QString("COM2"));
//    m_Serial->setBaudRate(115200);
//    m_Serial->setStopBits(QSerialPort::OneStop);
//    m_Serial->setParity(QSerialPort::NoParity);
//    m_Serial->setDataBits(QSerialPort::Data8);
//    m_Serial->setFlowControl(QSerialPort::NoFlowControl);

//    connect(m_Serial, SIGNAL(readyRead()), this, SLOT(SlotReadSerialData()));
//}

//void Srod7133cDialog::on_uninitBtn_clicked()
//{
//    if(m_Serial == nullptr)
//        return;
//    m_Serial->clear();
//    m_Serial->flush();
//    m_Serial->close();
//    delete m_Serial;
//    m_Serial = nullptr;
//}

//void Srod7133cDialog::on_startBtn_pressed()
//{
//    if(m_Serial == nullptr)
//        return;
//    qDebug()<<" ******** init" << m_Serial->open(QIODevice::ReadWrite);
//}

//void Srod7133cDialog::on_stopBtn_pressed()
//{
//    if(m_Serial == nullptr)
//        return;
//    m_Serial->close();
//}

//void Srod7133cDialog::HandleRecv()
//{
//    if(m_DataBuf.at(0) != (char)0xAA || m_DataBuf.at(1) != (char)0xAA)
//    {
//        m_DataBuf.clear();
//        return;
//    }
//    if(m_DataBuf.at(2) != (char)0xF3 || m_DataBuf.at(7) != (char)0x6C)
//    {
//        m_DataBuf.clear();
//        return;
//    }
//    if(m_DataBuf.at(8) == (char)0x10)
//    {
//        QByteArray data;
//        data.clear();
//        data.append(m_DataBuf.at(9));
//        data.append(m_DataBuf.at(10));
//        emit SigJoystickCmd((int)Srod::Device::JOYSTICK_CMD_CAR_MOVE, data);
//        m_DataBuf[4] = (char)0x42;
//        m_Serial->write(m_DataBuf);
//        m_Serial->waitForBytesWritten(10);
//    }
//    m_DataBuf.clear();
//}

//void Srod7133cDialog::SlotReadSerialData()
//{
//    m_DataBuf.append(m_Serial->readAll());
//    HandleRecv();
//}

void Srod7133cDialog::on_ComCBox_currentTextChanged(const QString &arg1)
{
    ui->TestBtn->setChecked(false);
}
