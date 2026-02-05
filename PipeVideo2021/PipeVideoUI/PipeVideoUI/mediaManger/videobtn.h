#ifndef VIDEOBTN_H
#define VIDEOBTN_H

#include <QWidget>

namespace Ui {
class VideoBtn;
}

class VideoBtn : public QWidget
{
    Q_OBJECT

public:
    explicit VideoBtn(QString p_image, int p_time, int p_duration, QWidget *parent = nullptr);
    ~VideoBtn();

protected:
    bool eventFilter(QObject* object, QEvent* event);

signals:
    void SigClick(int p_time);

private:
    Ui::VideoBtn *ui;
    QPixmap m_Image;
    int m_nTime;
    int m_nDuration;
    int m_SkipValue;
};

#endif // VIDEOBTN_H
