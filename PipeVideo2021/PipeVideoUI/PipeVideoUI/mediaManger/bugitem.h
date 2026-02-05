#ifndef BUGITEM_H
#define BUGITEM_H

#include <QWidget>
#include "SrodPipeVideoDefine.pb.h"
#include <QMap>
#include "homepage/painterwidget.h"

namespace Ui {
class BugItem;
}

class BugItem : public QWidget
{
    Q_OBJECT

public:
    explicit BugItem(QString &imagepath, QString &dirpath, QMap<QString,Srod::PipeVideo::Bug> &DefectInfo, QWidget *parent = nullptr);
    ~BugItem();
public:
    void InitText(Srod::PipeVideo::Bug *p_bugInfo);
    void InitData();

protected:
    bool eventFilter(QObject* obj, QEvent* event);
public slots:
    void on_DefectremarkVal_textChanged();
    void on_NodefectBtn_stateChanged(int arg1);
    void on_MainlineBtn_clicked(bool checked);
    void on_ManholeBtn_clicked(bool checked);
    void on_LateralBtn_clicked(bool checked);

    void on_DefectgroupsCBox_currentIndexChanged(int index);
    void on_DefectcodeCBox_currentIndexChanged(int index);
    void on_SubcodeCBox_currentIndexChanged(const QString &arg1);

    void SlotCheckChanged(bool arg);
    void SlotGetText();
    void SlotSetImg(QPixmap map);

    void on_HeadBox_stateChanged(int arg1);
public:
    bool GetCheckState();
    QString GetBugName();
     void GetReportData();
signals:
    void SigSetBug(Srod::PipeVideo::Bug &m_BugInfo);
    void SigSetCheck(bool state);

public:
    Ui::BugItem *ui;
    QString m_currentpath; //图片名
    QString m_dirpath;  //文件路径
    double m_distance;// 距离
    QString m_remark; //备注
    QString m_code; //缺陷代码
    QString m_descripe; //缺陷描述
    QString m_position;  //缺陷位置
    QString m_fullcode;
    QMap<QString,Srod::PipeVideo::Bug> m_DefectInfo;
    Srod::PipeVideo::Bug m_BugInfo;//用来修改对应的信息
    QList<const char*> m_DefectGroups;
    QList<const char*> m_DefectCode;
    QList<const char*> m_DefectCodeSimple;
    QList<const char*> m_DefectSubcode;
    QList<const char*> m_DefectSubcodeSimple;

    PainterWidget* m_PosWidget;
    bool checkstate;
};

#endif // BUGITEM_H
