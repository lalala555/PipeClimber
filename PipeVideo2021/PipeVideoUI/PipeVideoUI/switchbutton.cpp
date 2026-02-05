#include "SwitchButton.h"
#include <QPainter>
#include <QMouseEvent>
#include <QEasingCurve>

SwitchButton::SwitchButton(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(80, 35); // 比原来宽一点，为了放文字

    m_animation = new QPropertyAnimation(this, "offset", this);
    m_animation->setDuration(200);
    m_animation->setEasingCurve(QEasingCurve::InOutQuad);

    m_offset = m_margin;
}

void SwitchButton::setChecked(bool checked)
{
    if (m_checked == checked)
        return;

    m_checked = checked;

    int endValue = checked ? width() - height() + m_margin : m_margin;
    m_animation->stop();
    m_animation->setStartValue(m_offset);
    m_animation->setEndValue(endValue);
    m_animation->start();

    emit toggled(checked);
    update();
}

void SwitchButton::setOffset(int offset)
{
    m_offset = offset;
    update();
}

void SwitchButton::mousePressEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    setChecked(!m_checked);
}

void SwitchButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // 背景
    QRectF bgRect(0, 0, width(), height());
    p.setPen(Qt::NoPen);
    p.setBrush(m_checked ? m_onColor : m_offColor);
    p.drawRoundedRect(bgRect, height() / 2, height() / 2);

    // 滑块
    qreal knobDiameter = height() - 2 * m_margin;
    QRectF knobRect(m_offset, m_margin, knobDiameter, knobDiameter);
    p.setBrush(Qt::white);
    p.drawEllipse(knobRect);

    // 文字
    p.setPen(Qt::white);
    QFont font = p.font();
    font.setBold(true);
    p.setFont(font);

    QString text = m_checked ? "开" : "关";
    QRect textRect = rect();
    textRect.adjust(10, 0, -10, 0);
    p.drawText(textRect, Qt::AlignCenter, text);
}
