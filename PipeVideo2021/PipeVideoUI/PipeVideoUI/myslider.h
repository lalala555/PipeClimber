#ifndef MYSLIDER_H
#define MYSLIDER_H

#include <QObject>
#include <QWidget>
#include <QSlider>

class MySlider : public QSlider
{
    Q_OBJECT
public:
    explicit MySlider(QWidget *parent = nullptr);
    void mousePressEvent(QMouseEvent *ev);
signals:
     void costomSliderClicked(int value);//自定义的鼠标单击信号，用于捕获并处理
};

#endif // MYSLIDER_H
