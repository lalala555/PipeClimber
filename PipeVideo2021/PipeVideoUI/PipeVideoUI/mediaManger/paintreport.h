#ifndef PAINTREPORT_H
#define PAINTREPORT_H

#include <QWidget>
#include <QWidget>
#include <QPoint>
#include <QMap>
#include <QPainter>
#include <QPen>

namespace Ui {
class PaintReport;
}

class PaintReport : public QWidget
{
    Q_OBJECT

public:
    explicit PaintReport(double length, int imgnum , QString units,int unit = 25,  QWidget *parent = nullptr);
    ~PaintReport();
protected:
    void  StartPaint();
    void DrawVerticalScale(QPainter *painter,QPen *pen);

public:
    //根据点的位置
    void DrawMainPic(double currentlength, QString imagepath, QString remark);
    //顺序排列
    void DrawMainPicByOrder(double currentlength, int picpos, QString imagepath, QString remark, QString code, QString descripe, QString position);
    void CopyPic();
    void CopyPicOne();
    QList<QString> GetImagePath();

private:
    Ui::PaintReport *ui;
    QPoint m_ptZero;
    QMap<int,QPoint> m_pos; //此时的长度对应的管道内的位置
    QPoint m_topleft; //左上角开始点
    QPoint m_bottomleft; //右下角结束点
    QPixmap m_map;
    QImage m_image;
    QString m_unit;
public:
    int rulerlength; //刻度尺长度
    double pipelength; //管道长度
    int unitlength; //每米在图上占的像素大小，默认15px；
    int distance;//刻度尺与管道的距离，默认20px；
    int pipewidth; //管道半径，默认20px；
    int ellipser; //椭圆半径，默认8px
    int bugpos; //在几米的地方出的问题
    int imageheight = 2016; //分隔出的每张图片的gao度
    QList<QString> pathList;

    //画图
    QPainter *m_painter;
    QPen* m_pen;
};

#endif // PAINTREPORT_H
