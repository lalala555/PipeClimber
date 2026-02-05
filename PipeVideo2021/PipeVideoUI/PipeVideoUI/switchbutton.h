#ifndef SWITCHBUTTON_H
#define SWITCHBUTTON_H

#pragma once
#include <QWidget>
#include <QColor>
#include <QPropertyAnimation>

class SwitchButton : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int offset READ offset WRITE setOffset)

public:
    explicit SwitchButton(QWidget *parent = nullptr);

    void setChecked(bool checked);
    bool isChecked() const { return m_checked; }

    int offset() const { return m_offset; }
    void setOffset(int offset);

signals:
    void toggled(bool checked);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    bool m_checked = false;
    int m_offset = 0;
    int m_margin = 3;
    QColor m_onColor = QColor(0, 180, 0);
    QColor m_offColor = QColor(160, 160, 160);
    QPropertyAnimation *m_animation = nullptr;
};
#endif // SWITCHBUTTON_H
