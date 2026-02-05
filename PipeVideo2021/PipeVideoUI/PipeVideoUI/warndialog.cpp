#include "warndialog.h"
#include "ui_warndialog.h"

WarnDialog::WarnDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WarnDialog)
    ,m_MaxTime(5)
    ,m_WariningType(0)
{
    ui->setupUi(this);
    m_ReTimer = new QTimer(this);
    m_ReTimer->setTimerType(Qt::PreciseTimer);
    connect(m_ReTimer,&QTimer::timeout,this,&WarnDialog::SlotsUpdateTime);
}

WarnDialog::~WarnDialog()
{
    delete ui;
}

void WarnDialog::ReStartTimer()
{
  ui->OkBtn->setText(tr("我已知晓") + "(5秒)");
  m_ReTimer->start(1000);
}

void WarnDialog::SetText(const QString &text)
{
  ui->TextLab->setText(text);
}

void WarnDialog::SetDescribe(const QString &text)
{
    ui->DescribeLab->setText(text);
}

void WarnDialog::SetTitle(const QString &text)
{
    ui->label->setText(text);
}

void WarnDialog::SetBtnText(const QString &btn1text, const QString &btn2text)
{
    ui->NoTipBtn->setText(btn1text);
    ui->OkBtn->setText(btn2text);
}

void WarnDialog::SlotsUpdateTime()
{
   m_MaxTime--;
   if(m_MaxTime == 0)
   {
       //做出不再提示的操作
       this->close();
   }
   ui->OkBtn->setText(tr("我已知晓") + "("+QString::number(m_MaxTime) + tr("秒")+ ")");
}

void WarnDialog::on_OkBtn_clicked()
{
  this->close();
}

void WarnDialog::on_NoTipBtn_clicked()
{

}

void WarnDialog::on_CloseBtn_clicked()
{

}
