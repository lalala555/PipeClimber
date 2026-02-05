#ifndef SHAPE_H
#define SHAPE_H
#include <QPoint>
#include <QPainter>
#include <QPointF>
#include <QVector>


class Shape
{
public:

    enum Code
    {
        Circle = 0,
        Rect,
        Line,
        Arrowhead,
        Text
    };

    Shape();

    void setStart(QPoint s);
    void setEnd(QPoint e);

    void setMovePoint(QPoint e);
    void setPointF(QPointF point_);
     //设置文字
    void setText(QString text);
    //设置字体
    void setFont(QFont font);
    //设置文本框
    void setRect(QRect rect);
    //设置字体大小
    void setFontSize(int size);

    void SetLinePnt(QVector<QPoint> line);
    void SetAllLine(QList<QVector<QPoint>> allline);
    QList<QVector<QPoint>> GetLinePnt();

    QPoint startPoint();
    QPoint endPoint();
    void setMoveStatus(bool status);
    virtual void paint(QPainter & painter) = 0;

protected:
    QPoint start;
    QPoint end;
    QPoint movePoint;
    QVector<QPointF> pointList;
    bool move_status;
    QString m_text;
    QFont m_font;
    QRect m_rect;
    int m_size;
    QList<QVector<QPoint>> linelist;
};

//圆形
class Circle :  public Shape
{
public:
    Circle();

    void paint(QPainter &painter);
};

//矩形
class Rect :  public Shape
{
public:
    Rect();

    void paint(QPainter &painter);
};

//线
class Line :  public Shape
{
public:
    Line();

    void paint(QPainter &painter);
};

//箭头
class Arrowhead :  public Shape
{
public:
    Arrowhead();

    void paint(QPainter &painter);

    //求箭头的两点坐标
    void CalcVertexes(double startX, double startY, double endX, double endY, double& x1, double& y1, double& x2, double& y2);
    //绘制箭头的多边形
    void DrawPolygon(QPolygonF &arrowHead);
};

//文字
class Text :  public Shape
{
public:
    Text();

    void paint(QPainter &painter);
private:
    //QGraphicsScene *pScene;

};

#endif // SHAPE_H
