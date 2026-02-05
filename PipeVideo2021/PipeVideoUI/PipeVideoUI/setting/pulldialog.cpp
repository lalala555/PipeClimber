#include "pulldialog.h"
#include "ui_pulldialog.h"
#include "SrodDeviceDefine.pb.h"

PullDialog::PullDialog(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PullDialog)
{
    ui->setupUi(this);
    memset(m_CableCarEle, 0, 64);
    InitUI();
    QRegExp regx("^[0-9]$|^[0-9]{2}$|^[1][0-9]{2}$|^[2][0-4][0-9]$|^[2][5][0-5]$");
    ui->lineEdit->setValidator(new QRegExpValidator(regx,this));

}

PullDialog::~PullDialog()
{
    delete ui;
}

void PullDialog::InitUI()
{
   m_list.append(ui->lineEdit_2);
   m_list.append(ui->lineEdit_9);
   m_list.append(ui->lineEdit_5);
   m_list.append(ui->lineEdit_3);
   m_list.append(ui->lineEdit_4);
   m_list.append(ui->lineEdit_6);
   m_list.append(ui->lineEdit_8);
   m_list.append(ui->lineEdit_7);
   m_list.append(ui->lineEdit_10);
   QRegExp rx("^[1-9]|[1-9][0-9]|1[0-9]{1,2}|2[0-4][0-9]|25[0-5]$");
   QRegExpValidator *pReg = new QRegExpValidator(rx, this);
   for(auto line:m_list)
   {
       line->setValidator(pReg);
   }

}

void PullDialog::SetEle(int value1, int value2)
{
   ui->checkBox->setChecked(value1 == 1 ? true:false);
   ui->lineEdit->setText(QString::number(value2));
}

void PullDialog::SetPull(QList<int> &valueList)
{
    int i = 0;
  for(auto value :valueList)
  {
      m_list[i]->setText(QString::number(value));
      i++;
  }
}

void PullDialog::Clear()
{
    for(auto line:m_list)
    {
        line->clear();
    }
    ui->lineEdit->clear();
    ui->checkBox->setCheckState(Qt::CheckState::Unchecked);
    ui->comboBox->setCurrentIndex(0);
}

void PullDialog::GetValue(uint16_t &value, uint8_t &value1, uint8_t &value2)
{
    value1 = (value >> 8 ) & 255; //高两位
    value2 = value & 255;  //低两位
}

void PullDialog::GetOther()
{
    QString body = ui->comboBox->currentText();
    QString wheel = ui->comboBox_2->currentText();
  if(body == "S190A")
   {
     bodyType = 0;
   }
  else if(body == "S190B")
  {
      bodyType = 1;
  }

  else if(body == "S190C")
  {
      bodyType = 6;
  }
  else if(body == "S150A")
  {
      bodyType = 2;
  }
  else if(body == "S150B")
  {
      bodyType = 3;
  }
  else if(body == "S100B")
  {
      bodyType = 4;
  }
  else if(body == "S100C")
  {
      bodyType = 5;
  }
  if(wheel == "70(DN150)" || wheel == "76(DN100)")
  {
      wheelDiameter = 0;
  }
 else  if(wheel == "100(DN200)" || wheel == "100(DN150)")
  {
      wheelDiameter = 1;
  }
  else if(wheel == "130(DN300)" || wheel == "130(DN250)" || wheel == "130(DN200)")
  {
       wheelDiameter = 2;
  }
  else if(wheel == "200(DN400)" || wheel == "180(DN400)")
  {
       wheelDiameter = 3;
  }
  else if(wheel == "230(DN400)")
  {
       wheelDiameter = 4;
  }
  else if(wheel == "风电轮")
  {
       wheelDiameter = 5;
  }
  m_CableCarEle[18] = (char)bodyType;
  m_CableCarEle[19] = (char)wheelDiameter;
}

void PullDialog::on_pushButton_2_clicked()
{

    m_CableCarEle[0] = ui->checkBox->isChecked()? (char) 0x01 : (char) 0x00 ;
    int value  = ui->lineEdit->text().toInt();
    m_CableCarEle[1] = (char) value;
    int p_len = 2;
    emit SigCmd(Srod::Device::CABLE_CAR_CTRL_ELECTRIC,m_CableCarEle,p_len);
}

void PullDialog::on_pushButton_4_clicked()
{
    //写入
    int i = 0;
    for(auto line : m_list)
    {
        uint16_t value = line->text().toInt();
        uint8_t value1 = 0x00;
        uint8_t value2 = 0x00;
        GetValue(value,value1,value2);
        m_CableCarEle[i] = value1;
        m_CableCarEle[i+1] = value2;
        i+=2;
    }
    GetOther();
    int p_len = 20;
    emit SigCmd(Srod::Device::CABLE_CAR_CTRL_SET_PULL,m_CableCarEle,p_len);
}

void PullDialog::on_pushButton_clicked()
{
    emit SigQueryCmd(4);
}

void PullDialog::on_pushButton_3_clicked()
{
     emit SigQueryCmd(5);
}

void PullDialog::on_comboBox_currentTextChanged(const QString text)
{
    if(text == "S190A" || text == "S190B")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("100(DN200)");
        ui->comboBox_2->addItem("130(DN300)");
        ui->comboBox_2->addItem("200(DN400)");
        ui->comboBox_2->addItem("230(DN400)");
    }
    else if(text == "S150A")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("70(DN150)");
        ui->comboBox_2->addItem("100(DN200)");
        ui->comboBox_2->addItem("130(DN300)");
        ui->comboBox_2->addItem("200(DN400)");
        ui->comboBox_2->addItem("230(DN400)");
        ui->comboBox_2->addItem("风电轮");
    }
    else if(text == "S150B")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("130(DN250)");
        ui->comboBox_2->addItem("180(DN400)");
    }
    else if(text == "S100B")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("76(DN150)");
        ui->comboBox_2->addItem("100(DN200)");
        ui->comboBox_2->addItem("130(DN300)");
    }
    else if(text == "S100C")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("76(DN150)");
        ui->comboBox_2->addItem("100(DN200)");
        ui->comboBox_2->addItem("130(DN300)");
    }
    else if(text == "S190C")
    {
        ui->comboBox_2->clear();
        ui->comboBox_2->addItem("100(DN200)");
        ui->comboBox_2->addItem("130(DN300)");
        ui->comboBox_2->addItem("200(DN400)");
        ui->comboBox_2->addItem("230(DN400)");
    }
}

void PullDialog::on_comboBox_2_currentTextChanged(const QString text)
{
    if(ui->comboBox->currentText() == "S190A" || ui->comboBox->currentText() == "S190B")
    {
        if( text == "100(DN200)")
        {
            ui->lineEdit_2->setText("190");
            ui->lineEdit_9->setText("190");
            ui->lineEdit_5->setText("200");
            ui->lineEdit_3->setText("210");
            ui->lineEdit_4->setText("210");
            ui->lineEdit_6->setText("210");
            ui->lineEdit_8->setText("210");
            ui->lineEdit_7->setText("210");
            ui->lineEdit_10->setText("220");
        }
        else if(text == "130(DN300)")
        {
            ui->lineEdit_2->setText("180");
            ui->lineEdit_9->setText("200");
            ui->lineEdit_5->setText("200");
            ui->lineEdit_3->setText("200");
            ui->lineEdit_4->setText("210");
            ui->lineEdit_6->setText("220");
            ui->lineEdit_8->setText("230");
            ui->lineEdit_7->setText("240");
            ui->lineEdit_10->setText("250");
        }
        else if(text == "200(DN400)")
        {
            ui->lineEdit_2->setText("200");
            ui->lineEdit_9->setText("210");
            ui->lineEdit_5->setText("230");
            ui->lineEdit_3->setText("240");
            ui->lineEdit_4->setText("250");
            ui->lineEdit_6->setText("260");
            ui->lineEdit_8->setText("270");
            ui->lineEdit_7->setText("280");
            ui->lineEdit_10->setText("290");
        }
        else if(text == "230(DN400)")
        {
            ui->lineEdit_2->setText("200");
            ui->lineEdit_9->setText("210");
            ui->lineEdit_5->setText("220");
            ui->lineEdit_3->setText("240");
            ui->lineEdit_4->setText("250");
            ui->lineEdit_6->setText("260");
            ui->lineEdit_8->setText("270");
            ui->lineEdit_7->setText("280");
            ui->lineEdit_10->setText("290");
        }
    }
    else if(ui->comboBox->currentText() == "S150A")
    {
         if( text == "70(DN150)")
         {
             ui->lineEdit_2->setText("210");
             ui->lineEdit_9->setText("210");
             ui->lineEdit_5->setText("210");
             ui->lineEdit_3->setText("210");
             ui->lineEdit_4->setText("210");
             ui->lineEdit_6->setText("200");
             ui->lineEdit_8->setText("200");
             ui->lineEdit_7->setText("200");
             ui->lineEdit_10->setText("200");
         }
        else  if( text == "100(DN200)")
         {
             ui->lineEdit_2->setText("200");
             ui->lineEdit_9->setText("200");
             ui->lineEdit_5->setText("200");
             ui->lineEdit_3->setText("200");
             ui->lineEdit_4->setText("200");
             ui->lineEdit_6->setText("190");
             ui->lineEdit_8->setText("190");
             ui->lineEdit_7->setText("190");
             ui->lineEdit_10->setText("200");
         }
         else  if( text == "130(DN300)")
          {
              ui->lineEdit_2->setText("200");
              ui->lineEdit_9->setText("200");
              ui->lineEdit_5->setText("200");
              ui->lineEdit_3->setText("200");
              ui->lineEdit_4->setText("190");
              ui->lineEdit_6->setText("190");
              ui->lineEdit_8->setText("190");
              ui->lineEdit_7->setText("190");
              ui->lineEdit_10->setText("200");
          }
         else  if( text == "200(DN400)")
          {
              ui->lineEdit_2->setText("215");
              ui->lineEdit_9->setText("215");
              ui->lineEdit_5->setText("215");
              ui->lineEdit_3->setText("210");
              ui->lineEdit_4->setText("210");
              ui->lineEdit_6->setText("210");
              ui->lineEdit_8->setText("210");
              ui->lineEdit_7->setText("215");
              ui->lineEdit_10->setText("214");
          }
         else  if( text == "230(DN400)")
          {
              ui->lineEdit_2->setText("210");
              ui->lineEdit_9->setText("210");
              ui->lineEdit_5->setText("200");
              ui->lineEdit_3->setText("200");
              ui->lineEdit_4->setText("210");
              ui->lineEdit_6->setText("210");
              ui->lineEdit_8->setText("210");
              ui->lineEdit_7->setText("220");
              ui->lineEdit_10->setText("220");
          }
         else  if( text == "风电轮")
          {
              ui->lineEdit_2->setText("220");
              ui->lineEdit_9->setText("220");
              ui->lineEdit_5->setText("206");
              ui->lineEdit_3->setText("206");
              ui->lineEdit_4->setText("208");
              ui->lineEdit_6->setText("210");
              ui->lineEdit_8->setText("212");
              ui->lineEdit_7->setText("215");
              ui->lineEdit_10->setText("215");
          }
    }
    else if(ui->comboBox->currentText() == "S150B")
    {
         if( text == "130(DN250)")
         {
             ui->lineEdit_2->setText("118");
             ui->lineEdit_9->setText("112");
             ui->lineEdit_5->setText("104");
             ui->lineEdit_3->setText("104");
             ui->lineEdit_4->setText("106");
             ui->lineEdit_6->setText("110");
             ui->lineEdit_8->setText("114");
             ui->lineEdit_7->setText("117");
             ui->lineEdit_10->setText("120");
         }
        else  if( text == "180(DN400)")
         {
             ui->lineEdit_2->setText("90");
             ui->lineEdit_9->setText("90");
             ui->lineEdit_5->setText("90");
             ui->lineEdit_3->setText("100");
             ui->lineEdit_4->setText("105");
             ui->lineEdit_6->setText("115");
             ui->lineEdit_8->setText("120");
             ui->lineEdit_7->setText("135");
             ui->lineEdit_10->setText("150");
         }
    }
    else if(ui->comboBox->currentText() == "S100B")
    {
        if( text == "76(DN150)")
        {
            ui->lineEdit_2->setText("35");
            ui->lineEdit_9->setText("40");
            ui->lineEdit_5->setText("45");
            ui->lineEdit_3->setText("50");
            ui->lineEdit_4->setText("55");
            ui->lineEdit_6->setText("60");
            ui->lineEdit_8->setText("70");
            ui->lineEdit_7->setText("80");
            ui->lineEdit_10->setText("90");
        }
        else  if( text == "100(DN200)")
        {
            ui->lineEdit_2->setText("40");
            ui->lineEdit_9->setText("45");
            ui->lineEdit_5->setText("50");
            ui->lineEdit_3->setText("55");
            ui->lineEdit_4->setText("60");
            ui->lineEdit_6->setText("75");
            ui->lineEdit_8->setText("90");
            ui->lineEdit_7->setText("105");
            ui->lineEdit_10->setText("120");
        }
        else  if( text == "130(DN300)")
        {
            ui->lineEdit_2->setText("35");
            ui->lineEdit_9->setText("50");
            ui->lineEdit_5->setText("65");
            ui->lineEdit_3->setText("75");
            ui->lineEdit_4->setText("90");
            ui->lineEdit_6->setText("105");
            ui->lineEdit_8->setText("115");
            ui->lineEdit_7->setText("130");
            ui->lineEdit_10->setText("145");
        }
    }
     else if(ui->comboBox->currentText() == "S100C")
    {
        if( text == "76(DN150)")
        {
            ui->lineEdit_2->setText("150");
            ui->lineEdit_9->setText("160");
            ui->lineEdit_5->setText("170");
            ui->lineEdit_3->setText("180");
            ui->lineEdit_4->setText("180");
            ui->lineEdit_6->setText("190");
            ui->lineEdit_8->setText("190");
            ui->lineEdit_7->setText("200");
            ui->lineEdit_10->setText("200");
        }
        else  if( text == "100(DN200)")
        {
            ui->lineEdit_2->setText("150");
            ui->lineEdit_9->setText("180");
            ui->lineEdit_5->setText("180");
            ui->lineEdit_3->setText("190");
            ui->lineEdit_4->setText("190");
            ui->lineEdit_6->setText("190");
            ui->lineEdit_8->setText("200");
            ui->lineEdit_7->setText("200");
            ui->lineEdit_10->setText("210");
        }
        else  if( text == "130(DN300)")
        {
            ui->lineEdit_2->setText("160");
            ui->lineEdit_9->setText("170");
            ui->lineEdit_5->setText("180");
            ui->lineEdit_3->setText("190");
            ui->lineEdit_4->setText("190");
            ui->lineEdit_6->setText("200");
            ui->lineEdit_8->setText("200");
            ui->lineEdit_7->setText("210");
            ui->lineEdit_10->setText("210");
        }
    }
      else if(ui->comboBox->currentText() == "S190C")
    {
         if(text == "100(DN200)")
         {
             ui->lineEdit_2->setText("180");
             ui->lineEdit_9->setText("180");
             ui->lineEdit_5->setText("180");
             ui->lineEdit_3->setText("170");
             ui->lineEdit_4->setText("170");
             ui->lineEdit_6->setText("170");
             ui->lineEdit_8->setText("170");
             ui->lineEdit_7->setText("170");
             ui->lineEdit_10->setText("180");
         }
         else if(text == "130(DN300)")
         {
             ui->lineEdit_2->setText("160");
             ui->lineEdit_9->setText("160");
             ui->lineEdit_5->setText("160");
             ui->lineEdit_3->setText("160");
             ui->lineEdit_4->setText("160");
             ui->lineEdit_6->setText("150");
             ui->lineEdit_8->setText("150");
             ui->lineEdit_7->setText("150");
             ui->lineEdit_10->setText("150");
         }
         else if(text == "200(DN400)")
         {
             ui->lineEdit_2->setText("160");
             ui->lineEdit_9->setText("160");
             ui->lineEdit_5->setText("170");
             ui->lineEdit_3->setText("170");
             ui->lineEdit_4->setText("170");
             ui->lineEdit_6->setText("170");
             ui->lineEdit_8->setText("170");
             ui->lineEdit_7->setText("170");
             ui->lineEdit_10->setText("170");
         }
         else if(text == "230(DN400)")
         {
             ui->lineEdit_2->setText("160");
             ui->lineEdit_9->setText("160");
             ui->lineEdit_5->setText("160");
             ui->lineEdit_3->setText("160");
             ui->lineEdit_4->setText("160");
             ui->lineEdit_6->setText("160");
             ui->lineEdit_8->setText("160");
             ui->lineEdit_7->setText("160");
             ui->lineEdit_10->setText("170");
         }
    }
}
