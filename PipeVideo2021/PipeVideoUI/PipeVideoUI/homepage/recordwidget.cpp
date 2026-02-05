#include "recordwidget.h"
#include "ui_recordwidget.h"
#include <QMouseEvent>

recordwidget::recordwidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::recordwidget)
{
    ui->setupUi(this);
    m_ptimer = new QTimer(this);
    connect(m_ptimer,SIGNAL(timeout()),this,SLOT(updatetime()));
    ui->timer->setDigitCount(8);
    TimeRecord = new QTime(0, 0, 0); //初始化时间
    ui->timer->display(TimeRecord->toString("hh:mm:ss"));
    m_press = false;
    //setUpdatesEnabled(false);
}

recordwidget::~recordwidget()
{
    delete ui;
}

void recordwidget::startRecord()
{
    m_ptimer->start(1000);
}

void recordwidget::stopRecord()
{
    m_ptimer->stop();    //计时器停止
    TimeRecord->setHMS(0,0,0); //时间设为0
    ui->timer->display(TimeRecord->toString("hh:mm:ss")); //显示00:00:00
}

void recordwidget::mousePressEvent(QMouseEvent *event)
{
   m_press = true;
   m_startpoint = QCursor::pos();
  int aa = 0;
}

void recordwidget::mouseMoveEvent(QMouseEvent *event)
{
    //大窗口
    QRect rect(QPoint(186,58),QPoint(1734,928));
    //固定在ci范围
     QRect rect3(QPoint(191,63),QPoint(1729,923));
    //通过当前坐标获得整个矩形的当前坐标
    //小窗口左上点
    QPoint point1(event->globalPos() - event->pos() );
    //右下点
    QPoint point2(event->globalPos() - event->pos() + QPoint(190,52));
    QRect rect1(QPoint(QCursor::pos() - event->pos()),QSize(150,42));
   if(m_press && rect.left() <= point1.rx() &&  rect.top() <= point1.ry()&& rect.bottom() >= point2.ry() && rect.right() >= point2.rx() )
    {
      // if(m_press)
       // {
        m_endpoint = QCursor::pos();
        float xDis = m_endpoint.x() - m_startpoint.x();				//计算移动后和按下时的坐标差x
        float yDis = m_endpoint.y() - m_startpoint.y();				//计算移动后和按下时的坐标差y
       // 移动后的矩形
        QRect rect2(QPoint(this->pos().x() + xDis, this->pos().y()+yDis),QSize(190,52));
        //移动后不能超过边界
        if(rect3.contains(rect2))
       {
            this->move(this->pos().x() + xDis, this->pos().y()+yDis);	//让自定义按钮的位置加上坐标差，并移动至加上移动距离之后的位置
            m_startpoint = QCursor::pos();
        }
    }
}

void recordwidget::mouseReleaseEvent(QMouseEvent *e)
{
     m_press = false;
}

void recordwidget::updatetime()
{
    *TimeRecord = TimeRecord->addSecs(1);
     ui->timer->display(TimeRecord->toString("hh:mm:ss"));
}
