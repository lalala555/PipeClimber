#include "remarkwidget.h"
#include "ui_remarkwidget.h"
#include <QMouseEvent>
#include <QPainter>

#define OP_QUERY  1
#define OP_UPDATE 2
#define scale 0.6
RemarkWidget::RemarkWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RemarkWidget)
{
    ui->setupUi(this);
   // setWindowFlags(windowFlags() | Qt::FramelessWindowHint);//去掉标题栏
   // setWindowFlags(Qt::WindowStaysOnTopHint);
   // setAttribute(Qt::WA_TranslucentBackground,this);
    ui->btn_ok->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->btn_clear->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->btn_cancel->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->textEdit->setAttribute(Qt::WA_TransparentForMouseEvents, true);

}

RemarkWidget::~RemarkWidget()
{
    delete ui;
}

void RemarkWidget::setIndex(int row)
{
    m_index = row;
}

void RemarkWidget::setPos()
{
    ui->textEdit->setText(value);
}

void RemarkWidget::mousePressEvent(QMouseEvent *event)
{
    if(ui->btn_ok->geometry().contains(event->pos()))
    {
        on_btn_ok_clicked();
    }
    if(ui->btn_clear->geometry().contains(event->pos()))
    {
        on_btn_clear_clicked();
    }
    if(ui->btn_cancel->geometry().contains(event->pos()))
    {
        on_btn_cancel_clicked();
    }
    if(event->button() == Qt::LeftButton)
    {
        mDragPos = event->globalPos() - frameGeometry().topLeft();
    }
}

void RemarkWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() == Qt::LeftButton)
    {
        move(event->globalPos() - mDragPos);//move的参数是对话框左上角的坐标，根据差值和当前鼠标点计算出移动的对话框左上角的坐标值
       // event->accept();
    }

}

void RemarkWidget::mouseReleaseEvent(QMouseEvent *e)
{
   finallyPos = (frameGeometry().topLeft() - QPoint(186,58)) * 0.62;
   OriPos = frameGeometry().topLeft();
}

void RemarkWidget::on_btn_clear_clicked()
{
    ui->textEdit->clear();
}

void RemarkWidget::on_btn_cancel_clicked()
{
   close();
}

void RemarkWidget::on_btn_ok_clicked()
{
  //  connect(this,&MainWindow::UpdateRemark,m_SettingObj, &SettingDialog::SlotUpdateRemark);

    Srod::PipeVideo::VideoOSDList m_OSDdata;
    char strCfg[10240] = { 0 };
    char buf[10240] = {0};
    int len = 10240;

    if(0 != SROD_PV_VideoOSDOperation(OP_QUERY , nullptr, 0, strCfg, &len))
        return;
    PBSerializer<Srod::PipeVideo::VideoOSDList>::ParseFromArray(m_OSDdata, strCfg, len);
    auto osdMap = m_OSDdata.mutable_osds(m_index)->mutable_osds();

    std::string val =ui->textEdit->toPlainText().toStdString();
    (*osdMap)["remark"].set_text(val);
    auto bodypos = (*osdMap)["remark"].mutable_body_pos();
   bodypos->set_x(finallyPos.x());
   bodypos->set_y(finallyPos.y());
     (*osdMap)["remark"].set_text(val);
    value = QString::fromStdString(val);
    len = m_OSDdata.osds(0).ByteSizeLong();
    int aa = m_OSDdata.osds(m_index).SerializeToArray(buf, 10240);
    int tt = SROD_PV_VideoOSDOperation(OP_UPDATE, buf, len, nullptr, 0);

    emit UpdateRemark(m_OSDdata);
    hide();
}
