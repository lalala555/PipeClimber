#ifndef MEDIAITEM_H
#define MEDIAITEM_H

#include <QWidget>
#include <QDateTime>

#define DELETEBTN   1
#define EDITBTN     2
#define CHECKBTN    3

namespace Ui {
class mediaItem;
}

class mediaItem : public QWidget
{
    Q_OBJECT

public:
    explicit mediaItem(int p_Row, bool isVideo, QWidget *parent = 0);
    ~mediaItem();

    void SetValue(const QPixmap* p_Image, const QString p_Filename, QDateTime p_Date, QString p_Founder, QString p_Info, qint64 p_Size);
    void SetValue(QPixmap p_Image, const QString p_Filename, QDateTime p_Date, QString p_Founder, QString p_Info, qint64 p_Size);
    void SetRow(int p_row);
    QString GetFilename();
    bool GetCheckBoxState();

/*也可以使用鼠标点击事件来做，但是需要处理点击其他行的逻辑*/
//protected:
//    void mousePressEvent(QMouseEvent *event);
private:
    void ChangeStyle(bool p_Change);

public slots:
    void SlotRowChanged(int p_Row);
    void SlotChecked(bool p_Checked);
    void SlotRowUpdate(int *p_Row, int p_len);

private slots:
    void on_DeleteBtn_clicked();
    void on_EditBtn_clicked();
    void on_CheckBtn_clicked();
    void on_HeadCBox_stateChanged(int arg1);

signals:
    void SigButtonOn(int p_Row, int p_Btn, QString p_name);

private:
    Ui::mediaItem *ui;

    QString m_FileName;
    QPixmap *m_Pixmap;
    int m_Row;
    bool m_Selected;
    bool m_isVideo;
    bool m_Checked;
};

#endif // MEDIAITEM_H
