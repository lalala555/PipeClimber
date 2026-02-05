#include "paintreport.h"
#include "ui_paintreport.h"
#include "QPainter"
#include "QPen"
#include "QDir"
#include "setting/settingdialog.h"

PaintReport::PaintReport(double length, int imgnum, QString units, int unit, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PaintReport)
{
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->setupUi(this);
    pipelength = length;
    //刻度尺的长度比管道长度多1m
    rulerlength = pipelength +1;
    //设置左上角点
    m_topleft= QPoint(100,30);
    //左下角点根据刻度尺的长度，1m占25px
    unitlength = unit;
    m_bottomleft = QPoint(100 ,30+ unitlength*rulerlength);

    distance = 30;
    pipewidth  = 30;
    ellipser = 8;
    bugpos = 0;
    m_unit = units;
    //绘制图片长度
    int height = (imgnum*288 > 45+ unitlength*rulerlength)? imgnum*288: unitlength*rulerlength;
 //   this->resize(2000,imgnum *180);
     this->resize(1800,height);
    int imageNum = 0;
    if(this->height()%imageheight == 0)
      imageNum = this->height()/imageheight;
    else
         imageNum = this->height()/imageheight + 1;
    m_image = QImage(QSize(this->width(),imageNum * imageheight),QImage::Format_ARGB32);
  //  m_image = QImage(QSize(this->width(),2800),QImage::Format_ARGB32);
    m_image.fill("white");
    pathList.clear();
    StartPaint();
}

PaintReport::~PaintReport()
{
    delete ui;
}

void PaintReport::StartPaint()
{
    m_painter =  new QPainter(&m_image);
    //设置字体
    QFont font(QStringLiteral("Microsoft YaHei"), 15);
    m_painter->setFont(font);
    //设置画刷
    m_pen = new QPen(Qt::black, 1);
    m_pen->setWidth(1);
    m_painter->setPen(*m_pen);
    m_painter->translate(0, 0);

    //绘制整体背景
    m_painter->fillRect(this->rect(), QColor(255,255,255));

    //抗锯齿绘制
    m_painter->setRenderHint(QPainter::Antialiasing);

    //绘制垂直刻度尺
    this->DrawVerticalScale(m_painter, m_pen);

    //绘制单位
    if(m_unit == "foot")
        m_unit = "ft";
    if(m_unit == "meter")
        m_unit = "m";
    m_painter->drawText(QPoint(m_topleft.x()-10,m_topleft.y() -10),m_unit);
    //绘制椭圆,默认刻度尺与椭圆的距离为20
    m_painter->drawEllipse(QPoint(m_topleft.x() + distance+ pipewidth,m_topleft.y()),pipewidth,ellipser);
    //绘制圆柱体两端的线
    QPoint pos1(m_topleft.x() + distance,m_topleft.y());
    QPoint pos2(m_topleft.x() + distance,m_topleft.y() + pipelength*unitlength);
    QPoint pos3(m_topleft.x() + distance + 2*pipewidth,m_topleft.y());
    QPoint pos4(m_topleft.x() + distance+2*pipewidth,m_topleft.y() + pipelength*unitlength);
    m_painter->drawLine(pos1, pos2);
    m_painter->drawLine(pos3, pos4);

    m_painter->drawEllipse(QPoint(m_topleft.x() + distance+ pipewidth,m_topleft.y() + pipelength*unitlength),pipewidth,ellipser);
  //  if(bugpos != 0)

}

void PaintReport::DrawVerticalScale(QPainter *painter, QPen *pen)
{
    //绘制一条垂直坐标线
    QPoint ptBegin(m_topleft);
    QPoint ptEnd(m_bottomleft);
    painter->drawLine(ptBegin, ptEnd);
    float fDrawTop = ptEnd.y();
     int nIndex = 0;
     int nScaleWidth = 20; //刻度线宽度
     while (fDrawTop >= 0)
    {
         if(nIndex > rulerlength)
             break;
        if (nIndex % 5 == 0)
        {
            //绘制刻度值
           nScaleWidth =  15 ;
            //绘制文本
            QString sText = QString::number(nIndex / 10) + 1;
            int fontWidth = fontMetrics().width(sText);
            int nleft = ((m_topleft.x() - nScaleWidth) - fontWidth) / 3 - 30 ;
           //   if(fDrawTop > 15*nIndex +45)
            //  {
                      painter->drawText(QPoint( nleft + 60, unitlength*nIndex +45),QString::number(nIndex));
           //   }
        }
        else
        {
            pen->setWidth(1);
            painter->setPen(*pen);
            //当是中间节点时，长度要比一般的长
            nScaleWidth = (nIndex % 5) == 0 ? 10 : 6;
        }
        //绘制刻度值
      //  if(fDrawTop > 15*nIndex +45 )
     //   {
          painter->drawRect(QRectF(m_topleft.x()-nScaleWidth , unitlength*nIndex+45, nScaleWidth, 0.1));
          m_pos.insert(nIndex,QPoint(m_topleft.x(),unitlength*nIndex+45));
    //    }

     //   fDrawTop -= m_fInterval * m_fZoom;
        nIndex += 1;
     }
}

void PaintReport::DrawMainPic(double currentlength,QString path,QString remark)
{
    int length = currentlength;
    QPoint currentpos = m_pos.value(length);
    //需要从刻度尺平移到管道内部
    QPoint finallypos = currentpos +QPoint(60,0);
    //箭头的位置
    QPoint arrow(finallypos - QPoint(13,28));
    QPixmap arrowmap("E:\\errow.png");
    m_painter->drawPixmap(arrow.x(),arrow.y(),26,28,arrowmap);
    //画横线
    QPoint rightpos = finallypos +QPoint(20,0);
    m_painter->drawLine(finallypos,rightpos);
    //第一个折点
    QPoint pos1 = rightpos+QPoint(300,200);
    m_painter->drawLine(rightpos,pos1);
    m_painter->drawText(pos1 - QPoint(0,10),QString::number(currentlength));
    m_painter->drawText(pos1 +QPoint(0,20),remark);
    //第二个折点
    QPoint pos2 = pos1 + QPoint(1000,0);
    m_painter->drawLine(pos1,pos2);
    QPixmap Roll(path);
    m_painter->drawPixmap(pos2.x(),pos2.y()-20,300,140,Roll);
}

void PaintReport::DrawMainPicByOrder(double currentlength, int picpos,QString imagepath, QString remark,QString code,QString descripe,QString position)
{
      QPixmap Roll(imagepath);
     // m_painter->drawPixmap(1300,picpos,400,120,Roll.scaled(96,54));
     // m_painter->drawPixmap(800,picpos,480,270,Roll.scaled(480,270));
      m_painter->setRenderHint(QPainter::Antialiasing);
      m_painter->setRenderHint(QPainter::HighQualityAntialiasing);
      m_painter->setRenderHint(QPainter::SmoothPixmapTransform, true);
      QPixmap scaledPixmap = Roll.scaled(
         480,240,
          Qt::KeepAspectRatio,
          Qt::SmoothTransformation  // 使用高质量缩放
      );

      m_painter->drawPixmap(1300,picpos,scaledPixmap);



      //第一个折点
      QPoint pos1 = QPoint(1300,picpos  + 75);
      //第二个折点
      QPoint pos2 = QPoint(280,picpos + 75);
      //画备注
      QString tt = QString::number(currentlength,'f',2) + m_unit;
      m_painter->drawText(pos2 - QPoint(0,15),tt);
     // m_painter->drawText(pos2 +QPoint(0,20),remark);
      m_painter->drawLine(pos1,pos2);
      //画代码
      m_painter->drawText(pos2 + QPoint(120,-15),code);
      //画描述
      m_painter->drawText(pos2 + QPoint(200,-15),descripe);
      //画位置
     m_painter->drawText(pos1 + QPoint(-200,-15),position);
      //连接第二个点和起点
      int length = currentlength;
      QPoint currentpos = m_pos.value(length);
      //需要从刻度尺平移到管道内部
      QPoint finallypos = currentpos +QPoint(60,0);
      //箭头的位置
      QPoint arrow(finallypos - QPoint(13,28));
      QPixmap arrowmap("E:\\errow.png");
      m_painter->drawPixmap(arrow.x(),arrow.y(),26,28,arrowmap);
      //画横线
      QPoint rightpos = finallypos +QPoint(30,0);
      m_painter->drawLine(finallypos,rightpos);
      m_painter->drawLine(pos2,rightpos);

}

void PaintReport::CopyPic()
{
    pathList.clear();
    int imageNum = 0;
    if(this->height()%imageheight == 0)
      imageNum = this->height()/imageheight;
    else
         imageNum = this->height()/imageheight + 1;
   QString imagepath = QCoreApplication::applicationDirPath();
   m_image.save(imagepath + "/didi.jpg");
   QString dirpath = imagepath + "/reportimage";
   QDir dir(dirpath);
   if(!dir.exists())
   {
       bool ret = dir.mkdir(dirpath);
   }
   else
   {
       dir.removeRecursively();
       bool ret = dir.mkdir(dirpath);
   }

   for(int i = 0; i < imageNum;i++)
   {
         QImage image;
           image.fill("white");
           image  = m_image.copy(0,imageheight * i,1800,imageheight);

         QString ss = dirpath + "/image" +QString::number( i) + ".jpg";
         image.save(dirpath + "/image" +QString::number( i) + ".jpg");
         pathList.append(dirpath + "/image" +QString::number( i) + ".jpg");
   }
}

void PaintReport::CopyPicOne()
{
    pathList.clear();
    int imageNum = 0;
    if(this->height()%imageheight == 0)
      imageNum = this->height()/imageheight;
    else
         imageNum = this->height()/imageheight + 1;
    QString imagepath = QCoreApplication::applicationDirPath();
    QString dirpath = imagepath + "/reportimage";
    QDir dir(dirpath);
    if(!dir.exists())
    {
        bool ret = dir.mkdir(dirpath);
    }
    else
    {
        dir.removeRecursively();
        bool ret = dir.mkdir(dirpath);
    }
    m_image.save(dirpath + "/image" +QString::number(0) + ".jpg");

    pathList.append(dirpath + "/image" +QString::number(0) + ".jpg");
}

QList<QString> PaintReport::GetImagePath()
{
    return pathList;
}


