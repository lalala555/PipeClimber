#include "shape.h"
#include "math.h"



#define PI acos(-1)
#define _USE_MATH_DEFINES
Shape::Shape()
{

}
void Shape::setStart(QPoint s)
{
    start = s;
}

void Shape::setEnd(QPoint e)
{
    end = e;
}
void Shape::setMovePoint(QPoint e)
{
    movePoint=e;
}
void Shape::setPointF(QPointF point_)
{
    pointList.push_back(point_);
}

void Shape::setText(QString text)
{
    m_text = text;
}

void Shape::setFont(QFont font)
{
    m_font = font;
}

void Shape::setRect(QRect rect)
{
    m_rect = rect;
}

void Shape::setFontSize(int size)
{
    m_size = size;
}

void Shape::SetLinePnt(QVector<QPoint> line)
{
   // linelist.append(line);
}

void Shape::SetAllLine(QList<QVector<QPoint> > allline)
{
   linelist = allline;
}

QList<QVector<QPoint>> Shape::GetLinePnt()
{
   return linelist;
}
QPoint Shape::startPoint()
{
    return start;
}

QPoint Shape::endPoint()
{
    return end;
}

void Shape::setMoveStatus(bool status )
{
    move_status=status;
}

Circle ::Circle()
{

}
void Circle ::paint(QPainter &painter)
{
     painter.drawEllipse(start.x(), start.y(),end.x() - start.x(), end.y() - start.y());
}

Rect ::Rect()
{

}
void Rect ::paint(QPainter &painter)
{
   painter.drawRect(start.x(), start.y(),end.x() - start.x(), end.y() - start.y());
}

Line ::Line()
{

}
void Line ::paint(QPainter &painter)
{
    for(int i=0; i<linelist.size(); ++i)
       {
           const QVector<QPoint>& line = linelist.at(i);
           for(int j=0; j<line.size()-1; ++j)
           {
               painter.drawLine(line.at(j), line.at(j+1));
           }
       }
}

Arrowhead ::Arrowhead()
{

}
void Arrowhead ::paint(QPainter &painter)
{
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(Qt::red);
    QPolygonF arrowHead;
    DrawPolygon(arrowHead);
    painter.drawLine(start.x(), start.y(),end.x(),end.y());
    painter.drawPolygon(arrowHead);
    painter.setBrush(Qt::transparent);
}

void Arrowhead::CalcVertexes(double startX, double startY, double endX, double endY, double &x1, double &y1, double &x2, double &y2)
{
    double arrowLength = 10;      // 箭头长度，一般固定
    double arrowDegrees = 0.5;    // 箭头角度，一般固定

    // 求 y / x 的反正切值
    double angle = atan2(endY - startY, endX - startX) + 3.1415926;

    // 求得箭头点 1 的坐标
    x1 = endX + arrowLength * cos(angle - arrowDegrees);
    y1 = endY + arrowLength * sin(angle - arrowDegrees);

    // 求得箭头点 2 的坐标
    x2 = endX + arrowLength * cos(angle + arrowDegrees);
    y2 = endY + arrowLength * sin(angle + arrowDegrees);

}

void Arrowhead::DrawPolygon(QPolygonF &arrowHead)
{
    qreal arrowSize = 20;

       QLineF line(end, start);

       double angle = atan2(-line.dy(), line.dx());
       QPointF arrowP1 = line.p1() + QPointF(sin(angle + PI / 3) * arrowSize,
                                             cos(angle + PI / 3) * arrowSize);
       QPointF arrowP2 = line.p1() + QPointF(sin(angle + PI - PI / 3) * arrowSize,
                                             cos(angle + PI - PI / 3) * arrowSize);

       arrowHead.clear();
       arrowHead << line.p1() << arrowP1 << arrowP2;
}

Text ::Text()
{

}
void Text ::paint(QPainter &painter)
{
    //
     QFont font("Microsoft YaHei",m_size);
     painter.setFont(font);
     painter.drawText(m_rect,m_text);
}
