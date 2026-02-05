#ifndef PHOTOEDITOR_H
#define PHOTOEDITOR_H

#include <QDialog>
#include <QFileInfo>
#include <QTimer>
#include <QAction>
#include "SrodPipeVideoDefine.pb.h"
#include <QImage>
#include "shape.h"
#include <QGraphicsTextItem>
#include <QLineEdit>
#include "texteditwidget.h"
#include <QButtonGroup>
#include "photoformen.h"
#include "defectform.h"

typedef struct LengthStruct{
    QString Textvalue;
    int x;
    int y;
}LengthList;

namespace Ui {
class photoEditor;
}

class PhotoEditor : public QDialog
{
    Q_OBJECT

public:
    explicit PhotoEditor(const QFileInfo p_fileInfo, QString p_language, QString p_standard, QWidget *parent = 0);
    ~PhotoEditor();
    void SetPhotoInfo(QString p_pipeNo, QString p_distance, QString p_time);
    void LoadConfig();
    void SetVideoName(QString p_video);
    void LoadTimerStart();
    void SetTime(QString time,QString dbpath,QString datetime);

      int SaveBug();
      void test();


protected:
    //绘图事件
    void paintEvent(QPaintEvent *);
    //鼠标按下事件
    void mousePressEvent(QMouseEvent *event);
    //鼠标移动事件
    void mouseMoveEvent(QMouseEvent *event);
    //鼠标松开事件
    void mouseReleaseEvent(QMouseEvent *e);

private:
    void InitUI();
    void InitUI_EN(QString p_standard);
    void InitLaser();
    float calculate_width(QList<QPoint> laserPnt, QPoint startPoint, QPoint endPoint);
    void draw_width_gauge_lines( QPixmap &tempPix, QPainter &painter,float scale);
    int ReadBug();
  //  int SaveBug();
    int DeleteBug();
    void SetBugInfo();
    void GetBugInfo();
    void SelectBugType(int p_type);
    void AddCurrentLaserPoint();
    void DrawSetting(QPixmap* p_pix);
    //绘图字体设置
    void InitText();

private slots:
    void on_CancelBtn_clicked();
    void on_SaveBtn_clicked();
    //画圆
    void on_SelectBtn_clicked(bool checked);
     //画线
    void on_DrawLineBtn_clicked(bool checked);
    //画箭头
    void on_ArrowBtn_clicked(bool checked);
    //文字
    void on_TextBtn_clicked(bool checked);
    //矩形
    void on_SquareBtn_clicked(bool checked);
    //撤销绘图
    void on_pushButton_clicked();
    //点击菜单
    void onActionclicked(QAction *action);
    void on_CloseBtn_clicked();

    void on_StartPosValue_currentIndexChanged(int index);
    void on_StopPosValue_currentIndexChanged(int index);
    void on_FileNameEditBtn_clicked();
    void SlotloadTmpTimeout();
    void on_NoDefCBox_stateChanged(int arg1);
    void on_StructuralDefCBox_stateChanged(int arg1);
    void on_FuncDefCBox_stateChanged(int arg1);


    void on_DefNameCBox_currentIndexChanged(int index);
    void on_DefLevelCBox_currentIndexChanged(int index);

    void on_LaserPointerBtn_clicked(bool checked);
    void on_LineBtn_clicked(bool checked);
    void on_InsertLineBtn_clicked();
    void on_RevokeBtn_clicked();
public:
     Srod::PipeVideo::Bug m_BugInfo;
     QString m_CurrentVideo;
     DefectForm* m_DefectFormEn;
     PhotoFormEn* m_BottomFormEn;
private:
    Ui::photoEditor *ui;
    QFileInfo m_CurrentFile;
   // QString m_CurrentVideo;
    PainterWidget *m_PosWidget;
    int m_StartPos;
    int m_StopPos;
    QPixmap m_CurrentPixmap;
    QString m_CurrentPipeNo;
    QString m_CurrentDistance;
    QString m_CurrentTime;
    QTimer m_LoadTmpTimer;

    QColor m_CurrentColor;
    QColor  lastColor;
    int m_PainterMode;
    QList<QPoint> laserPoint;
    QList<QPoint> widthGaugeStartPntList;
    QList<QPoint> widthGaugeEndPntList;
    QList<QColor> lineColorList;
    LengthList m_CurrentLength;
    QList<LengthList> m_LengthList;
    QPoint widthGaugeStartPnt;
    QPoint widthGaugeEndPnt;
    bool isFirstPoint;
    QStringList m_StructuralDefectList;
    QStringList m_FunctionalDefectList;
    int m_DefectType;
   // Srod::PipeVideo::Bug m_BugInfo;
    QString m_DBpath;
    QString m_Titlepath;
    float m_ScaleX;
    float m_ScaleY;
   // DefectForm* m_DefectFormEn;
   // PhotoFormEn* m_BottomFormEn;
    QString m_Language;

    Shape::Code currShapeCode; //绘制的图形形状
    Shape *shape;  //图形
    bool perm;
    QList<Shape*> shapeList; //已经绘制的图形内存
   //  QList<Shape> shapeList1; //已经绘制的图形内存
protected:
    bool bDraw = false;             //是否处于绘制状态
    bool bLeftClick;            //是否已经开始左键点击，同时标识是否开始进行绘制
    bool bMove;             //是否处于绘制时的鼠标移动状态
    bool bDoubleClick;
    QVector<QPointF> pointList;
    QList<QVector<QPoint>> _lines; //绘制线时候的所有线
    QPixmap m_pixmap; //图片编辑的成员变量，唯一标识，用来保存
    TextEditWidget * pWidget; //用来编辑文字的文本框，唯一
    QButtonGroup * pBtnGroup; //按钮组，用来存放绘图按钮
    QMenu * pMenu; //一级菜单
    QAction *pFontColor; //选择文字颜色
    QAction *pFontSize;  //选择文字尺寸
    int m_size;//字体尺寸
    bool m_bUpdate;
    QString m_RecordTime;  //所属的录像的时间戳
    QString m_CurrentTimeStamp;  //当前图片创建时候的时间戳
};

#endif // PHOTOEDITOR_H
