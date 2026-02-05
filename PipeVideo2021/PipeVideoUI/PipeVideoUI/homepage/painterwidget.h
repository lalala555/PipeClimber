#ifndef PAINTERWIDGET_H
#define PAINTERWIDGET_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QPixmap>

//p_type 0: roll 1: pitch

enum class  PainterType{
    PAINTER_TYPE_ROLL = 0,
    PAINTER_TYPE_PITCH = 1,
    PAINTER_TYPE_IMAGE = 2,
    PAINTER_TYPE_POSITION = 3,
};

class PainterWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PainterWidget(PainterType p_type, QWidget *parent = nullptr);
    ~PainterWidget();
    void SetAngle(int p_angle);
    void SetPixmap(const QString p_filePath);
    void SetPosition(int p_Start, int p_Stop);

protected:
    void paintEvent(QPaintEvent *);

private:
    PainterType m_Type;
    int m_nAngle;
    QPixmap *m_CurrentImage;
    int m_Start;
    int m_Stop;
};

#endif // PAINTERWIDGET_H
