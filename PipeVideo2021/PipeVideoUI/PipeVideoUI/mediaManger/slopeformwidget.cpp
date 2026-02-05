#include "slopeformwidget.h"
#include "ui_slopeformwidget.h"
#include "SrodPipeVideoApi.h"
#include "SrodPipeVideoDefine.pb.h"
#include "PBSerializer.h"
#include <stdlib.h>
#include <QPrinter>
#include <QPainter>
#include <QFileDialog>
#include "warningdialog.h"
#include "exception"
SlopeFormWidget::SlopeFormWidget(QString &Dbpath,QString &language, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SlopeFormWidget)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    lowseries = new QLineSeries();
    highseries = new QLineSeries();
    m_Language = language;
    m_xmax = 0.0;
    m_Dbpath = Dbpath;
    m_slope = 0;
    m_limit = 0;
    ReadTask();
    ReadSurPos();
    ui->lineEdit_14->setText(QString::number(GetAvg(),'f',2));
    ui->lineEdit_27->setText(QString::number(GetAvg(),'f',2));
    Read();
    DrawChart();
    InitWidget();

}

SlopeFormWidget::~SlopeFormWidget()
{
    delete ui;
}

int SlopeFormWidget::ReadTask()
{
    int  dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        int len = 1024;
        //读取task信息
        int ret = SROD_PV_QueryTitle( buf, &len);
        PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(m_TaskInfo, buf, len);
        if(ret != 0)
            return ret;
        InitUI();
        SROD_PV_UninitDataService();
    }
    return 0;
}

void SlopeFormWidget::InitUI()
{
    ui->lineEdit_7->setText(GetValues(m_TaskInfo.inspect_org().c_str()));
    ui->lineEdit_8->setText(GetValues(m_TaskInfo.inspect_location().c_str()));
    ui->lineEdit_20->setText(GetValues(m_TaskInfo.inspect_date().c_str()));
    ui->lineEdit_12->setText(QString::number(m_TaskInfo.pipe_diameter(),'f',2));
    ui->lineEdit_17->setText(GetValues(m_TaskInfo.pipe_matrial().c_str()));
    ui->lineEdit_23->setText(QString::number(m_TaskInfo.pipe_length(),'f',2));
    ui->lineEdit_9->setText(QString("%1~%2").arg(m_TaskInfo.start_manhole_code().c_str()).arg(m_TaskInfo.end_manhole_code().c_str()));
    ui->lineEdit_15->setText(GetValues(m_TaskInfo.inspect_direction().c_str()));
}

int SlopeFormWidget::ReadSurPos()
{
    int  dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0)
    {
        char buf[2048] = {0};
        int len = 2048;
        Srod::PipeVideo::SlopeList temp;
        //读取surpos信息
        if(SROD_PV_QueryAllSurPos(buf, &len) != 0)
            return -1;
        if (PBSerializer<Srod::PipeVideo::SlopeList>::ParseFromArray(temp, buf, len) != 0)
            return -1;
       int size =  temp.slopes_size();
       for(int i = 0; i < size; i++)
       {
           pair<double, double>  point;
           point.first = temp.slopes(i).meter();
           point.second = temp.slopes(i).height();
           int time  = temp.slopes(i).postime();
           m_surposes.push_back(point);
           m_postimes.push_back(time);
       }

        //  int ret = SROD_PV_QueryAllSurPos(surposes,postimes,(void*) surposes);
      //  int ret = SROD_PV_QueryAllSurPos(&m_surposes,&m_postimes);
      //  m_surposes = surposes;
      //  m_postimes = postimes;

        SROD_PV_UninitDataService();
    }
    return 0;
}

int SlopeFormWidget::Read()
{
    std::list<std::pair<double ,double>>::iterator it1;
    for (it1 = m_surposes.begin();it1 != m_surposes.end();it1++)
    {
        //  double pos1 = atof(it1->first);
        //   double pos2 = atof(it1->second);
        int ss = 1;
    }
    return 0;
}

void SlopeFormWidget::DrawChart()
{
    //选出最大x和y
    double x_max = 0;
    double y_max = 0;
    double x_min = 0;
    double y_min = 0;
    m_chart = new QChart();
    // chart->setTitle("简单函数曲线");

    //       cview->setChart(chart);
    //       setCentralWidget(cview);

    //创建折现序列
    seriesS = new QSplineSeries;
    seriesS->setName(tr("实测值"));
    //点序列
    series = new QScatterSeries();

    series->setName(tr("起伏点"));
    series->setMarkerSize(6);
    series->setPointLabelsVisible();
    series->setPointLabelsFormat("@yPoint");
    series->setPointLabelsClipping(false);
    series->setPointLabelsColor(Qt::blue);
    m_chart->addSeries(seriesS);

    //添加数据绘制
    QList<std::pair<double, double>> poses = QList<std::pair<double, double>>::fromStdList(m_surposes);
    if(poses.size() > 0)
       x_min = poses.at(0).first;
    std::list<std::pair<double ,double>>::iterator it1;
    for (it1 = m_surposes.begin();it1 != m_surposes.end();it1++)
    {
        if(it1->first > x_max)
            x_max = it1->first;
        if(it1->first < x_min)
            x_min = it1->first;

        if(it1->second > y_max)
            y_max = it1->second;
        if(it1->second < y_min)
            y_min = it1->second;
        //  double pos1 = atof(it1->first);
        //   double pos2 = atof(it1->second);
        seriesS->append(it1->first,it1->second);
        series->append(it1->first,it1->second);
        //  series->setPointLabelsFormat("lalala");
    }
    m_xmin = x_min;
    //创建坐标轴
    axisX = new QValueAxis;
    axisX->setRange(x_min,x_max);
    m_xmax = x_max;
    ui->lineEdit_23->setText(QString::number(m_xmax,'f',2));

    m_chart->setAxisX(axisX,seriesS);
    m_chart->setAnimationOptions(QChart::SeriesAnimations);//设置曲线呈动画显示

    // chart->setAxisX(axisX,series);
    // axisX->setTickCount(5);

    axisY = new QValueAxis;
    double max = qMax(abs(y_min),abs(y_max));
    axisY->setRange(-max -100, max +100);

    //axisY->setTickCount(10);
    m_chart->setAxisY(axisY,seriesS);
    // chart->setAxisY(axisX,series);
    m_chart->addSeries(series);
   m_chart->createDefaultAxes();
   m_chart->axes().at(0)->setTitleText("meter(m)");
   m_chart->axes().at(1)->setTitleText("height(mm)");
    ui->SlopeWidget->setChart(m_chart);

}

void SlopeFormWidget::InitWidget()
{
    QList<int> postime = QList<int>::fromStdList(m_postimes);
    std::list<std::pair<double ,double>>::iterator it1;
    int posnum = m_surposes.size();
    int num = 2;
    if(posnum > 99 && posnum < 1000)
        num = 3;
    if(posnum >999 && posnum < 10000)
        num = 4;
    int rownum = 0;
    int detail = posnum%3;
    int firstnum = posnum/3;
     int secendnum = posnum/3;
     int thirdnum = posnum/3;
    if(detail == 0)
        rownum = posnum/3;
    if(detail == 1)
        firstnum +=1;
    if(detail == 2)
    {
        firstnum +=1;
        secendnum +=1;
    }
    if(firstnum + secendnum +thirdnum != posnum)
        return;

    QStringList header;
    header << "JNO" << "LEVEL[mm]" << "LEVEL(s)[mm]" << "SLOPE[%。]";
    ui->tableWidget1->setRowCount(firstnum);
    ui->tableWidget1->setColumnCount(4);
    ui->tableWidget1->verticalHeader()->setHidden(true);
    ui->tableWidget2->setRowCount(secendnum);
    ui->tableWidget2->setColumnCount(4);
    ui->tableWidget2->verticalHeader()->setHidden(true);
    ui->tableWidget3->setRowCount(thirdnum);
    ui->tableWidget3->setColumnCount(4);
    ui->tableWidget3->verticalHeader()->setHidden(true);
    ui->tableWidget1->setHorizontalHeaderLabels(header);
    ui->tableWidget2->setHorizontalHeaderLabels(header);
    ui->tableWidget3->setHorizontalHeaderLabels(header);
    //设置列宽
    ui->tableWidget1->setColumnWidth(0, 50);
    ui->tableWidget1->setColumnWidth(1, 80);
    ui->tableWidget1->setColumnWidth(2, 85);
    ui->tableWidget1->setColumnWidth(3, 85);

    ui->tableWidget2->setColumnWidth(0, 50);
    ui->tableWidget2->setColumnWidth(1, 80);
    ui->tableWidget2->setColumnWidth(2,85);
    ui->tableWidget2->setColumnWidth(3, 85);

    ui->tableWidget3->setColumnWidth(0, 50);
    ui->tableWidget3->setColumnWidth(1, 80);
    ui->tableWidget3->setColumnWidth(2, 90);
    ui->tableWidget3->setColumnWidth(3, 90);
    //去掉网格线
    ui->tableWidget1->setShowGrid(false);
    ui->tableWidget2->setShowGrid(false);
    ui->tableWidget3->setShowGrid(false);
    int i = 0;
    for (it1 = m_surposes.begin();it1 != m_surposes.end();it1++)
    {

        if(i < firstnum)
        {
            ui->tableWidget1->setItem(i,0,new QTableWidgetItem(QString("J%1").arg(i,num,10,QChar(0))));
            ui->tableWidget1->setItem(i,1,new QTableWidgetItem(QString::number(it1->first)));
            ui->tableWidget1->setItem(i,2,new QTableWidgetItem(QString::number(postime.at(i))));
            ui->tableWidget1->setItem(i,3,new QTableWidgetItem(QString::number(it1->second)));
            for(int j = 0 ; j < 4;j++)
            {
                ui->tableWidget1->item (i,j)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            }

        }
        else if(i >= firstnum && i < firstnum + secendnum)
        {
            ui->tableWidget2->setItem(i - firstnum,0,new QTableWidgetItem(QString("J%1").arg(i,num,10,QChar(0))));
            ui->tableWidget2->setItem(i - firstnum,1,new QTableWidgetItem(QString::number(it1->first)));
            ui->tableWidget2->setItem(i - firstnum,2,new QTableWidgetItem(QString::number(postime.at(i))));
            ui->tableWidget2->setItem(i - firstnum,3,new QTableWidgetItem(QString::number(it1->second)));
            for(int j = 0 ; j < 4;j++)
            {
                ui->tableWidget2->item (i - firstnum,j)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            }
        }
        else
        {
            ui->tableWidget3->setItem(i - firstnum - secendnum ,0,new QTableWidgetItem(QString("J%1").arg(i,num,10,QChar(0))));
            ui->tableWidget3->setItem(i -  firstnum - secendnum,1,new QTableWidgetItem(QString::number(it1->first)));
            ui->tableWidget3->setItem(i -  firstnum - secendnum,2,new QTableWidgetItem(QString::number(postime.at(i))));
            ui->tableWidget3->setItem(i -  firstnum - secendnum,3,new QTableWidgetItem(QString::number(it1->second)));
            for(int j = 0 ; j < 4;j++)
            {
                ui->tableWidget3->item (i -  firstnum - secendnum,j)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            }
        }
        i += 1;
    }
}

void SlopeFormWidget::UpdateLine()
{
    QList<QPointF> pointes = seriesS->points();
    for(int i = 0; i < seriesS->count();i++)
    {
        double pos1 = pointes.at(i).x();
        double pos2 = pointes.at(i).y();
        double limithigh = pos1 * m_slope + m_limit;
        double limitlow = pos1 * m_slope - m_limit;
        if(pos2 > limithigh)
        {
            seriesS->replace(i,QPointF(pos1,limithigh-10));
            series->replace(i,QPointF(pos1,limithigh-10));
        }
        if(pos2 < limitlow)
        {
            seriesS->replace(i,QPointF(pos1,limitlow+10));
            series->replace(i,QPointF(pos1,limitlow+10));
        }
       // QList<QPointF> pointes1 = seriesS->points();
    }
}

double SlopeFormWidget::GetAvg()
{
  QList<std::pair<double, double>> poses = QList<std::pair<double, double>>::fromStdList(m_surposes);
  double ky = 0;//斜率
  for(int i = 0; i < poses.size();i++)
  {
      std::pair<double, double> pos = poses.at(i);
       ky += pos.second/pos.first;
  }
  //测量平均值
  double avg = ky/poses.size();
  return avg;
}

QString SlopeFormWidget::GetValues(QString text)
{
    int index =  text.indexOf(":");
    QString right = text.right(text.size() - index - 1);
    return right;
}

void SlopeFormWidget::on_lineEdit_5_returnPressed()
{
    int value = ui->lineEdit_5->text().toInt();
    int value1 = ui->lineEdit_11->text().toInt();
    if(value == 0 )
        return;
    m_limit = value;
    double ky = m_xmax * value1;
    m_slope = value1;

    lowseries->clear();
    highseries->clear();
    lowseries->setPen(QPen(QBrush(Qt::black),2,Qt::DashLine));
    highseries->setPen(QPen(QBrush(Qt::black),2,Qt::DashLine));
    lowseries->append(m_xmin,-value);
    lowseries->setName(tr("合格上限"));
    highseries->setName(tr("合格下限"));
    lowseries->append(m_xmax,ky-value);
    highseries->append(m_xmin,value);
    highseries->append(m_xmax,ky+value);
    m_chart->addSeries(lowseries);
    m_chart->addSeries(highseries);
    m_chart->createDefaultAxes();
}

void SlopeFormWidget::on_lineEdit_11_returnPressed()
{
    int value = ui->lineEdit_5->text().toInt();
    int value1 = ui->lineEdit_11->text().toInt();
    if(value == 0 )
        return;
    m_limit = value;
    double ky = m_xmax * value1;
    m_slope = value1;

    lowseries->clear();
    highseries->clear();
    lowseries->setPen(QPen(QBrush(Qt::black),2,Qt::DashLine));
    highseries->setPen(QPen(QBrush(Qt::black),2,Qt::DashLine));
    lowseries->append(m_xmin,-value);
    lowseries->setName(tr("合格上限"));
    highseries->setName(tr("合格下限"));
    lowseries->append(m_xmax,ky-value);
    highseries->append(m_xmin,value);
    highseries->append(m_xmax,ky+value);
    m_chart->addSeries(lowseries);
    m_chart->addSeries(highseries);
    m_chart->createDefaultAxes();

}

void SlopeFormWidget::on_SaveBtn_clicked()
{
    QString file_path = QFileDialog::getSaveFileName(this,"Export PDF",QString(),"Report files (*.pdf);; All files (*)");
    file_path.replace("/","\\");
    if(file_path.isEmpty())
        return;

    //  QString file_path =  QFileDialog::getSaveFileName(this,tr("保存PDF"),QCoreApplication::applicationDirPath(),"pdf files(*.pdf)");
    ui->SaveBtn->hide();
    ui->AdjustBtn->hide();
    ui->CancelBtn->hide();
    QPixmap m_pixmap=QWidget::grab(QRect(this->rect()));

    QPainter painter;
    painter.drawPixmap(0, 0, m_pixmap);
    //QPrinter pic_printer(QPrinter::ScreenResolution);       //设置分辨率
    QPrinter pic_printer;
    pic_printer.setPageSize(QPrinter::A4);                  //设置纸张尺寸，默认不设置就是A4
    pic_printer.setOutputFormat(QPrinter::PdfFormat);       //设置输出格式pdf
    pic_printer.setOutputFileName(file_path);
    //  pic_printer.setOutputFileName("E:\\SlopeForm.pdf");
    painter.begin(&pic_printer);
    // QRect rect=painter.viewport();              //获取painter的视口区域
    // int factor=rect.width()/m_pixmap.width();         //计算painter视口区域与抓取图片区域的尺寸比例因子
    int factor = 1;
    painter.scale(factor*0.75,factor*0.75);       //绘制时按照比例因子放大
    painter.drawPixmap(10,10,m_pixmap);           //按照坐标画图

    painter.end();
    ui->SaveBtn->show();
    ui->AdjustBtn->show();
    ui->CancelBtn->show();

    WarningDialog dia;
    dia.SetTitle(tr("提示"));
    dia.SetBody(tr("保存成功"));
    dia.exec();
}

void SlopeFormWidget::on_AdjustBtn_clicked()
{
    UpdateLine();
}

void SlopeFormWidget::on_CancelBtn_clicked()
{
    this->close();
}
