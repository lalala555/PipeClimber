#ifndef RECORDWIDGET_H
#define RECORDWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QTime>

namespace Ui {
class recordwidget;
}

class recordwidget : public QWidget
{
    Q_OBJECT

public:
    explicit recordwidget(QWidget *parent = nullptr);
    ~recordwidget();
    //开始计时
    void startRecord();
    //停止计时并归零
    void stopRecord();
    //鼠标按下事件
    void mousePressEvent(QMouseEvent *event);
    //鼠标移动事件
    void mouseMoveEvent(QMouseEvent *event);
    //鼠标松开事件
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void updatetime();

public:
    QTimer *m_ptimer; //定时器，一秒钟响应一次
    QTime * TimeRecord;  //记录时间
    bool m_press; //是否按下
    QPoint  m_startpoint;//当前开始按下的坐标
    QPoint m_endpoint;//结束按下的坐标


private:
    Ui::recordwidget *ui;
};

#endif // RECORDWIDGET_H
