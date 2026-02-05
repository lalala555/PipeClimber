#ifndef REMARKWIDGET_H
#define REMARKWIDGET_H

#include <QWidget>
#include "SrodPipeVideoDefine.pb.h"
#include "PBSerializer.h"
#include "SrodPipeVideoApi.h"

namespace Ui {
class RemarkWidget;
}

class RemarkWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RemarkWidget(QWidget *parent = nullptr);
    ~RemarkWidget();
     void setIndex(int row);
     void setPos();
protected:
     //鼠标按下事件
     void mousePressEvent(QMouseEvent *event);
     //鼠标移动事件
     void mouseMoveEvent(QMouseEvent *event);
     //鼠标松开事件
     void mouseReleaseEvent(QMouseEvent *e);

public slots:
     void  on_btn_clear_clicked();
     void  on_btn_cancel_clicked();
     void  on_btn_ok_clicked();

signals:
     void UpdateRemark(Srod::PipeVideo::VideoOSDList OSDdata);

private:
    Ui::RemarkWidget *ui;
    int m_index = 0;
    QPoint mDragPos;
    QPoint  finallyPos;
    QPoint  OriPos;
    QString value = "";
    bool m_isIn = false;
};

#endif // REMARKIN_H
