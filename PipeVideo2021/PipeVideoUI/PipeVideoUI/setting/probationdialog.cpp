#include "probationdialog.h"
#include "ui_probationdialog.h"
#include <QProcess>
#include <QRegExpValidator>
#include "warningdialog.h"
#include "qdatetime.h"
#include <QDate>
#include "time.h"
#include "stdlib.h"
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QKeyEvent>
#include <QClipboard>
#include "common.h"

ProbationDialog::ProbationDialog(QString code, QString endtime, bool isdark, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ProbationDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/setting/probation.qss");
  //  ui->stackedWidget->setStyleSheet("color:#FFFFFF");
    if(isdark)
    {
        ui->normalpage->setStyleSheet("color:#FFFFFF");
        ui->expirepage->setStyleSheet("color:#FFFFFF");
    }
    else
    {
        ui->normalpage->setStyleSheet("color:#000000");
        ui->expirepage->setStyleSheet("color:#000000");
    }
    m_code = code;
    m_Endtime = endtime;
    memset(m_CableCarVal, 0, 64);
    InitUI();

    //判断当前时间是否已经过期
    //获取系统时间
    QDateTime time =QDateTime::currentDateTime();
    QString timeT = QString::number(time.toTime_t());   //将当前时间转为时间戳
    //判断此时是否已经过期
    if(timeT.toInt() >= m_Endtime.toInt())
    {
        //过期
         ui->stackedWidget->setCurrentIndex(1);
         //分离出电话号码并显示
         QString probationsnum = m_code;
         if(probationsnum == "")
        // 分离出时间戳和序列号和手机号
       {
         ui->label_6->setText("");
           return;
         }
       //  seriesnum = probationsnum.mid(7,6);

         QString seriesnum = "";
         seriesnum += probationsnum.at(4);
         seriesnum += probationsnum.at(9);
         seriesnum += probationsnum.at(13);
         seriesnum += probationsnum.at(14);
         seriesnum += probationsnum.at(18);
         seriesnum += probationsnum.at(19);
         probationsnum.remove(4,1);
         probationsnum.remove(8,1);
         probationsnum.remove(11,1);
         probationsnum.remove(11,1);
         probationsnum.remove(14,1);
         probationsnum.remove(14,1);
        QString tel = probationsnum.mid(0,7);
        qint64 number = StrToNum(tel);
        ui->label_6->setText(QString::number(number));
    }
    else
    {
        if(m_code == NULL)
        {
            //无验证码，此时处于锁机界面
            ui->stackedWidget->setCurrentIndex(1);
        }
        else
        {
            //有验证码，此时处于更换验证码页面
            ui->stackedWidget->setCurrentIndex(0);
            QDateTime dateTime = QDateTime::fromTime_t(m_Endtime.toLongLong());
                // 输出日期
             QString TStr = dateTime.toString("yyyy-MM-dd HH:mm:ss");
             ui->TimeLab->setText(TStr);
        }
    }

}

ProbationDialog::~ProbationDialog()
{
    delete ui;
}

QString ProbationDialog::GetCpuSeries()
{
    QProcess p;
    QString cmd("wmic cpu get processorid");
    p.start(cmd);
    p.waitForFinished();
    QString result = QString::fromLocal8Bit(p.readAllStandardOutput());
    QStringList list = cmd.split(" ");
    result = result.remove(list.last(), Qt::CaseInsensitive);
    result = result.replace("\r", "");
    result = result.replace("\n", "");
    result = result.simplified();
    return result;
}

void ProbationDialog::InitUI()
{
    ui->SerialLab->setText(GetCpuSeries());
    ui->SerialLab_2->setText(GetCpuSeries());
    ui->lineEdit1->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit2->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit3->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit4->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit1_2->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit2_2->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit3_2->setEchoMode(QLineEdit::EchoMode::Password);
    ui->lineEdit4_2->setEchoMode(QLineEdit::EchoMode::Password);
    QRegExpValidator* wordRule = new QRegExpValidator(QRegExp("[A-Z0-9][A-Z0-9][A-Z0-9][A-Z0-9][A-Z0-9]"), this);
    QRegExpValidator* telRule = new QRegExpValidator(QRegExp("[0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]"), this);

    ui->lineEdit1->setValidator(wordRule);
    ui->lineEdit2->setValidator(wordRule);
    ui->lineEdit3->setValidator(wordRule);
    ui->lineEdit4->setValidator(wordRule);
    ui->lineEdit1_2->setValidator(wordRule);
    ui->lineEdit2_2->setValidator(wordRule);
    ui->lineEdit3_2->setValidator(wordRule);
    ui->lineEdit4_2->setValidator(wordRule);
    ui->label_6->setValidator(telRule);
    QString one = m_code.mid(0, 5);
    QString two = m_code.mid(5, 5);
    QString three = m_code.mid(10, 5);
    QString four = m_code.mid(15, 5);
     ui->lineEdit1->setText(one);
     ui->lineEdit2->setText(two);
     ui->lineEdit3->setText(three);
     ui->lineEdit4->setText(four);
     ui->lineEdit1_2->setText(one);
     ui->lineEdit2_2->setText(two);
     ui->lineEdit3_2->setText(three);
     ui->lineEdit4_2->setText(four);
       //安装事件过滤器
     ui->lineEdit1->installEventFilter(this);
     ui->lineEdit2->installEventFilter(this);
     ui->lineEdit3->installEventFilter(this);
     ui->lineEdit4->installEventFilter(this);
     ui->lineEdit1_2->installEventFilter(this);
     ui->lineEdit2_2->installEventFilter(this);
     ui->lineEdit3_2->installEventFilter(this);
     ui->lineEdit4_2->installEventFilter(this);
     QWidget::setTabOrder(ui->lineEdit1,ui->lineEdit2); //1->2
     QWidget::setTabOrder(ui->lineEdit2,ui->lineEdit3); //2->5
     QWidget::setTabOrder(ui->lineEdit3,ui->lineEdit4); //5->3
     QWidget::setTabOrder(ui->lineEdit4,ui->lineEdit1); //3->4
     QWidget::setTabOrder(ui->lineEdit1_2,ui->lineEdit2_2); //1->2
     QWidget::setTabOrder(ui->lineEdit2_2,ui->lineEdit3_2); //2->5
     QWidget::setTabOrder(ui->lineEdit3_2,ui->lineEdit4_2); //5->3
     QWidget::setTabOrder(ui->lineEdit4_2,ui->lineEdit1_2); //3->4

}

qint64 ProbationDialog::StrToNum(QString str)
{
    QByteArray ba = str.toLatin1(); // must
    char * hexVal=ba.data();
    long long deciVal = 0;

    // 从右向左遍历字符串
    for (int i=strlen(hexVal)-1; i>=0; i--)
    {
        // 将字符转换为数字
        if (hexVal[i]>='0'&&hexVal[i]<='9')
        {
            deciVal += (hexVal[i] - 48)*pow(32, strlen(hexVal)-1-i);
        }
        else if (hexVal[i]>='A' &&hexVal[i]<='Z')
        {
            deciVal += (hexVal[i] - 55)*pow(32, strlen(hexVal)-1-i);
        }
    }
    return deciVal;
}

bool ProbationDialog::eventFilter(QObject *object, QEvent *event)
{
    if(QString(object->metaObject()->className()) == "QLineEdit")
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
            if (keyEvent->matches(QKeySequence::Paste))
            {
                int index = ui->stackedWidget->currentIndex();
                QClipboard *clip = QApplication::clipboard();
                QString value = clip->text();
                if(value.size() != 20)
                    return false;
                if(index == 0)
                {
                    ui->lineEdit1->setText(value.mid(0,5));
                    ui->lineEdit2->setText(value.mid(5,5));
                    ui->lineEdit3->setText(value.mid(10,5));
                    ui->lineEdit4->setText(value.mid(15,5));
                }
                else
                {
                    ui->lineEdit1_2->setText(value.mid(0,5));
                    ui->lineEdit2_2->setText(value.mid(5,5));
                    ui->lineEdit3_2->setText(value.mid(10,5));
                    ui->lineEdit4_2->setText(value.mid(15,5));
                }
                return true;
            }
            if(keyEvent->key() == Qt::Key_Backspace)
            {
                QLineEdit *pEdit = static_cast<QLineEdit*>(object);
                  int index = ui->stackedWidget->currentIndex();
                  if(index == 0)
                  {
                        if(object->objectName() == "lineEdit4")
                        {
                            if(pEdit->text() == NULL)
                            {
                              //  ui->lineEdit3->setCursorPosition(3);
                                ui->lineEdit3->setFocus();
                                 return true;
                            }
                        }
                        if(object->objectName() == "lineEdit3")
                        {
                            if(pEdit->text() == NULL)
                            {
                                ui->lineEdit2->setFocus();
                                 return true;
                            }
                        }
                        if(object->objectName() == "lineEdit2")
                        {
                            if(pEdit->text() == NULL)
                            {
                                ui->lineEdit1->setFocus();
                                 return true;
                            }
                        }

                  }
                  else
                  {
                      if(object->objectName() == "lineEdit4_2")
                      {
                          if(pEdit->text() == NULL)
                          {
                            //  ui->lineEdit3->setCursorPosition(3);
                              ui->lineEdit3_2->setFocus();
                               return true;
                          }
                      }
                      if(object->objectName() == "lineEdit3_2")
                      {
                          if(pEdit->text() == NULL)
                          {
                              ui->lineEdit2_2->setFocus();
                               return true;
                          }
                      }
                      if(object->objectName() == "lineEdit2_2")
                      {
                          if(pEdit->text() == NULL)
                          {
                              ui->lineEdit1_2->setFocus();
                               return true;
                          }
                      }
                  }
                    return false;
            }
            return false;
        }
         return false;
    }

}

void ProbationDialog::on_CancelBtn_clicked()
{  
    this->close();
    QDialog::reject();
}

void ProbationDialog::on_SaveBtn_clicked()
{
    WarningDialog dia;
     QString probationsnum = "";
    //获得当前页面
    int index = ui->stackedWidget->currentIndex();
        //获取验证号
    if(index == 0)
       probationsnum = ui->lineEdit1->text() + ui->lineEdit2->text() + ui->lineEdit3->text() + ui->lineEdit4->text();
    else
         probationsnum = ui->lineEdit1_2->text() + ui->lineEdit2_2->text() + ui->lineEdit3_2->text() + ui->lineEdit4_2->text();

    int size = probationsnum.size();
    if(size != 20)
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("验证码有误"));
        dia.exec();
        return;
    }
    m_code = probationsnum;
   // 分离出时间戳和序列号和手机号
    QString seriesnum = "";
  //  seriesnum = probationsnum.mid(7,6);


    seriesnum += probationsnum.at(4);
    seriesnum += probationsnum.at(9);
    seriesnum += probationsnum.at(13);
    seriesnum += probationsnum.at(14);
    seriesnum += probationsnum.at(18);
    seriesnum += probationsnum.at(19);
    probationsnum.remove(4,1);
    probationsnum.remove(8,1);
    probationsnum.remove(11,1);
    probationsnum.remove(11,1);
    probationsnum.remove(14,1);
    probationsnum.remove(14,1);
   QString tel = probationsnum.mid(0,7);

    //序列号
    QString seriesall = GetCpuSeries();
    QString right = seriesall.right(6);
    if(seriesnum != right)
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("验证码有误"));
        dia.exec();
        return;
    }
    QString time32 = probationsnum.right(7);
    QString time = QString::number(StrToNum(time32));

    //获取系统时间
    QDateTime time1 =QDateTime::currentDateTime();
    QString TStr1 = time1.toString("yyyy-MM-dd");
    QString timeT = QString::number(time1.toTime_t());   //将当前时间转为时间戳
    //时间戳转时间
    QDateTime dateTime = QDateTime::fromTime_t(time.toLongLong());
        // 输出日期
     QString TStr = dateTime.toString("yyyy-MM-dd");
    if(time.toLongLong() <= timeT.toLongLong() || TStr1.remove("-").toInt() >TStr.remove("-").toInt())
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("验证码过期"));
        dia.exec();
        return;
    }

     ui->TimeLab->setText(TStr);
     //保存验证码
     emit SignalsSaveCode(m_code,time);

     //在c盘写入到期时间
     QString path = "c:\\Program Files (x86)\\Srod";
     QDir rootdir1(path);
     if (!rootdir1.exists())
         bool ismkdir1 = QDir().mkdir(path);
     QString filepath = path + "\\" + "code.txt";
     bool exist = QFile::exists(filepath);

     QFile file(filepath);
     if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QFile::Truncate))
     {
         qDebug()<<"文件清空失败";
     }
     file.write(time.toUtf8());
     file.close();
     //如果同路径有激活码工具，删除
     QString currentpath = QCoreApplication::applicationDirPath();
     QString codepath = currentpath  + "\\ProduceCode.exe";
     //存在就删除
     QFile codefile(codepath);
     if(codefile.exists())
     {
         int ret =  codefile.remove();//QFile::remove(codefile);
     }
     dia.SetTitle(tr("提示"));
     dia.SetBody(tr("保存成功"));
     dia.exec();
     this->close();
     QDialog::accept();
}

void ProbationDialog::on_lineEdit1_textChanged(const QString &arg1)
{
   if(arg1.size() == 5)
   {
         ui->lineEdit2->setFocus();
   }
}

void ProbationDialog::on_lineEdit2_textChanged(const QString &arg1)
{
    if(arg1.size() == 5)
    {
          ui->lineEdit3->setFocus();
    }
}

void ProbationDialog::on_lineEdit3_textChanged(const QString &arg1)
{
    if(arg1.size() == 5)
    {
          ui->lineEdit4->setFocus();
    }
}

void ProbationDialog::on_lineEdit1_2_textChanged(const QString &arg1)
{
    if(arg1.size() == 5)
    {
          ui->lineEdit2_2->setFocus();
    }
}

void ProbationDialog::on_lineEdit2_2_textChanged(const QString &arg1)
{
    if(arg1.size() == 5)
    {
          ui->lineEdit3_2->setFocus();
    }
}

void ProbationDialog::on_lineEdit3_2_textChanged(const QString &arg1)
{
    if(arg1.size() == 5)
    {
          ui->lineEdit4_2->setFocus();
    }
}
