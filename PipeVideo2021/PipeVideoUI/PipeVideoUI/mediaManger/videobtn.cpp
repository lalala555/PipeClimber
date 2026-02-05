#include "videobtn.h"
#include "ui_videobtn.h"
#include <QPixmap>
#include <QBitmap>
#include <QDebug>

VideoBtn::VideoBtn(QString p_image, int p_time, int p_duration, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VideoBtn)
{
    ui->setupUi(this);
    ui->ImageLab->installEventFilter(this);
    ui->ImageLab->setMask(QPixmap(":/ImageResources/media/mask.png").mask());
    ui->BgLab0->setStyleSheet("border-image: url(:/ImageResources/media/locationBG.png);");
    ui->BgLab->setStyleSheet("border-image: url(:/ImageResources/media/videobtn4.png);");
    QPixmap origPix(p_image);
    m_Image = origPix.scaled(ui->ImageLab->width(), ui->ImageLab->height());
    ui->ImageLab->setPixmap(m_Image);
    ui->BgLab->setVisible(false);
    m_nTime = p_time;
    m_nDuration = p_duration;
    float scale = p_time / (p_duration + 0.0);
    m_SkipValue = scale * 1000;
}

VideoBtn::~VideoBtn()
{
    delete ui;
}

bool VideoBtn::eventFilter(QObject* object, QEvent* event)
{
    if(object == ui->ImageLab)
    {
        if(event->type() == QEvent::Enter)
        {
            ui->BgLab->setVisible(true);
            return true;
        }
        else if(event->type() == QEvent::Leave)
        {
            ui->BgLab->setVisible(false);
            return true;
        }
        else if(event->type() == QEvent::MouseButtonPress)
        {
            emit SigClick(m_SkipValue);
            return true;
        }
    }
    return false;
}
