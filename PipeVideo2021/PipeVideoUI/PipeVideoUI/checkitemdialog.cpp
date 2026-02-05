#include "checkitemdialog.h"
#include "ui_checkitemdialog.h"
#include <iterator>
#include <QListWidgetItem>
#include <QDebug>
#include <common.h>

CheckItemDialog::CheckItemDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CheckItemDialog)
    ,m_WarningItem(0)
{
    ui->setupUi(this);
    //setStyleSheet("");

    this->setWindowFlag(Qt::FramelessWindowHint);
   // this->setAttribute(Qt::WA_TranslucentBackground, true);
    bool aa = LoadStyleSheet(this, ":/uistyle/media/checkdialog.qss");
    connect(ui->SwitchWidget, &SwitchButton::toggled, this, &CheckItemDialog::onSwitchToggled);
}

CheckItemDialog::~CheckItemDialog()
{
    delete ui;
}

void CheckItemDialog::on_CloseBtn_clicked()
{
    close();
}

void CheckItemDialog::onSwitchToggled(bool checked)
{
    if(checked)
        qDebug() << "开";
    else
        qDebug() <<"关";

}

void CheckItemDialog::SlotUpdateCheckItem(QList<CheckItem> &checkitemlist)
{
   ui->listWidget->clear();
   m_WarningItem = 0;
   std::reverse(checkitemlist.begin(), checkitemlist.end()); // 先将列表逆序排列
   std::sort(checkitemlist.begin(), checkitemlist.end(), [](const CheckItem &a, const CheckItem &b) {
       return a.Level > b.Level;
   });
   for(auto item : checkitemlist)
   {
      CheckWidgetItem * widget = new CheckWidgetItem();
      if(item.Level == 1)
      {
        //widget->setStyleSheet( "#label{border-image: url(:/ImageResources/media/ok.png);background:transparent}");
          widget->setStyleSheet("QWidget{background:#3350D400} #label{border-image: url(:/ImageResources/media/ok.png);background:transparent} #TextLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 18px;color: #FF50D400;background:transparent;}  #DiscribeLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 16px;color: #9950D400;background:transparent;}");
            //widget->setStyleSheet("QWidget{background-color:#50D400} QPushButton{background:#B49741}");
      }

      else if(item.Level == 2)
      {
          widget->setStyleSheet("QWidget{background:#33B49741} #label{border-image: url(:/ImageResources/media/warn.png);background:transparent} #TextLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 18px;color: #FFB49741;background:transparent;}#DiscribeLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 16px;color: #99B49741;background:transparent}");

          m_WarningItem++;
      }
      else if(item.Level == 3)
      {
          widget->setStyleSheet("QWidget{background:#33D6000F} #label{border-image: url(:/ImageResources/media/error.png);background:transparent} #TextLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 18px;color: #FFD6000F;background:transparent} #DiscribeLab{font-family: Microsoft YaHei;font-weight: 400;font-size: 16px;color: #99D6000F;background:transparent}");
          m_WarningItem++;
      }
      widget->SetTitle(item.titletext);
      widget->SetDescribe(item.describe);
      ui->listWidget->setSpacing(10);
      QListWidgetItem *item2 = new QListWidgetItem();
      item2->setSizeHint(QSize(900, 85));
      ui->listWidget->addItem(item2);
      ui->listWidget->setItemWidget(item2, widget);

   }
   if(m_WarningItem == 0)
   {
      ui->TilteLab_2->clear();
      emit SigUpdateMainPic(true);
   }
   else
   {
       ui->TilteLab_2->setText(QString("       %1条异常提醒").arg(m_WarningItem));
       emit SigUpdateMainPic(false);
   }

}
