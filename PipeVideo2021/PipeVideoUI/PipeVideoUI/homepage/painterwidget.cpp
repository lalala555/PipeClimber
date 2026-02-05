#include "painterwidget.h"

PainterWidget::PainterWidget(PainterType p_type, QWidget *parent) : QWidget(parent)
{
    m_Type = p_type;
    m_nAngle = 0;
    m_CurrentImage = nullptr;
    m_Start = 0;
    m_Stop = 0;
}

PainterWidget::~PainterWidget()
{
    if(m_CurrentImage != nullptr)
        delete m_CurrentImage;
}

void PainterWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if(m_Type == PainterType::PAINTER_TYPE_ROLL)
    {
        QPixmap Roll(":/ImageResources/homepage/homeright-jiqi1.png");
        painter.translate(39, 35);
        painter.rotate(m_nAngle);
        painter.translate(-39, -35);
        painter.drawPixmap(12, 10, 54, 50, Roll);
    }
    else if(m_Type == PainterType::PAINTER_TYPE_PITCH)
    {
        QPixmap Pitch(":/ImageResources/homepage/homeright-jiqi2.png");
        painter.translate(40, 40);
        painter.rotate(m_nAngle);
        painter.translate(-40, -40);
        painter.drawPixmap(9, 15, 62, 50, Pitch);
    }
    else if(m_Type == PainterType::PAINTER_TYPE_IMAGE)
    {
        if(m_CurrentImage == nullptr)
            return;
        painter.drawPixmap(0, 0, this->width(), this->height(), *m_CurrentImage);
    }
    else if(m_Type == PainterType::PAINTER_TYPE_POSITION)
    {
        if(m_Start - m_Stop == 0)
            return;
        painter.setPen(QPen(QColor(0x1DB9E5), 6));
        //painter.setBrush()
        int startPos = 3 - m_Start;
        if(startPos < 0)
            startPos = 12 + startPos;
        startPos = startPos * 30 * 16;
        int distance = 0;
        int diff = m_Stop - m_Start;
        if(diff > 0)
            distance = diff * 30 * 16;
        else
            distance = (12 +  diff) * 30 * 16;
        painter.drawArc(QRectF(15, 18, 106, 102), startPos, 0 - distance);
    }
}

void PainterWidget::SetAngle(int p_angle)
{
    if(m_nAngle == p_angle)
        return;
    m_nAngle = p_angle;
    update();
}

void PainterWidget::SetPixmap(const QString p_filePath)
{
    m_CurrentImage = new QPixmap(p_filePath);
    update();
}

void PainterWidget::SetPosition(int p_Start, int p_Stop)
{
    m_Start = p_Start;
    m_Stop = p_Stop;
    update();
}
