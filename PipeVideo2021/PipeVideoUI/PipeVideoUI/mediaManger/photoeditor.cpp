#include "photoeditor.h"
#include "ui_photoeditor.h"
#include <QPainter>
#include <QPixmap>
#include <QImage>
#include <QColorDialog>
#include <QMouseEvent>
#include "SrodPipeVideoApi.h"
#include <QDebug>
#include "PBSerializer.h"
#include <QDateTime>
#include <QDir>
#include <QtMath>
#include "../common.h"
#include <QGraphicsView>
#include "texteditwidget.h"
#include <QMenu>
#include <QAction>





#define PHOTO_POSITION_STYLE      QStringLiteral("border-image: url(:/ImageResources/media/position.png);")

#define DEFECT_TYPE_NO      0x10
#define DEFECT_TYPE_STR     0x11
#define DEFECT_TYPE_FUN     0x12

//float scalex = 1600.0/1088.0;
//float scaley = 1200.0/612.0;

float scalex = 1920.0/1088.0;
float scaley = 1080/612.0;



PhotoEditor::PhotoEditor(const QFileInfo p_fileInfo, QString p_language, QString p_standard, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::photoEditor)
{
    //LoadStyleSheet(this, ":/mediaManger/photoeditor.qss");
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->setupUi(this);
    ui->FileNameEditBtn->setVisible(false);
    m_CurrentFile = p_fileInfo;
    m_PosWidget = nullptr;
    m_StartPos = 0;
    m_StopPos = 0;
    shape = NULL;
    bDraw = false;
    pWidget = NULL;
    m_BottomFormEn = nullptr;
    m_DefectFormEn = nullptr;
    m_size = 19;
    m_bUpdate = false;
    widthGaugeStartPnt = QPoint(0, 0);
    widthGaugeEndPnt = QPoint(0, 0);
    m_ScaleX = 1920.0 / 1088.0;
    m_ScaleY = 1920.0 / 1088.0;
  //  m_ScaleX = 1600.0 / 1088.0;
  //  m_ScaleY = 1200.0 / 612.0;
    m_Language = p_language;
    m_CurrentTimeStamp = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");

    if(p_language == "en")
    {
        InitUI_EN(p_standard);
    }
    else
    {
        InitUI();
        SelectBugType(DEFECT_TYPE_NO);
    }
    ui->RevokeBtn->setVisible(false);
    InitText();

    //未知原因的qss加载不上问题，延迟0.01s加载
    QTimer *pTimer = new QTimer(this);
    connect(pTimer,&QTimer::timeout,[=](){
         LoadStyleSheet(this, ":/uistyle/media/photoediter.qss");
    });
    //初始化隐藏撤销按钮
    ui->pushButton->hide();
	
	pTimer->setSingleShot(true);
    pTimer->setInterval(10);
    pTimer->start();
}

PhotoEditor::~PhotoEditor()
{
    if(pWidget != nullptr)
    {
        delete pWidget;
        pWidget = nullptr;
    }
    while(shapeList.count() > 0)
    {
        delete shapeList.at(0);
        shapeList.pop_front();
    }
    if(m_PosWidget != nullptr)
    {
        delete m_PosWidget;
        m_PosWidget = nullptr;
    }
    delete ui;
}

void PhotoEditor::SetPhotoInfo(QString p_pipeNo, QString p_distance, QString p_time)
{
    m_CurrentPipeNo = p_pipeNo;
    m_CurrentDistance = p_distance;
    m_CurrentTime = p_time;
    if(m_Language == "en")
    {
        m_DefectFormEn->SetRecordInfo(p_pipeNo, p_distance, p_time);
    }
    else
    {
        ui->PipeNum->setText(m_CurrentPipeNo);
        ui->DistanceText->setText(m_CurrentDistance);
        ui->TimeText->setText(m_CurrentTime);
    }
}

void PhotoEditor:: LoadConfig()
{
    QString path = m_CurrentFile.absolutePath();
    path += "\\Crawler_title.db";
    m_Titlepath = path;
    QString path1 = m_CurrentFile.filePath();
    QStringList list = path1.split("/");
    QString jpgName = list.at(list.size() - 1);
    Srod::PipeVideo::Bug  bug;
    if(SROD_PV_InitTitleService(path.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        int len = 1024;
        int ret = SROD_PV_QueryDbByJpg(jpgName.toStdString().c_str(), buf, &len);
        if(ret != 0)
            return;
        PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(bug, buf, len);
        SROD_PV_UninitDataService();
    }
    QString Dbpath =  m_CurrentFile.absolutePath() + "\\" + QString::fromStdString(bug.video_id());
     m_DBpath = Dbpath.replace("mp4","db");

    if(ReadBug() == 0)
    {
        if(m_Language == "en")
        {
            m_DefectFormEn->InitText(&m_BugInfo);
            m_BottomFormEn->InitText(&m_BugInfo);
        }
        else
            GetBugInfo();
    }
}

void PhotoEditor::SetVideoName(QString p_video)
{
    m_CurrentVideo = p_video;
    m_DBpath =  m_CurrentFile.absolutePath() + "/" + m_CurrentVideo.split(".").at(0) + ".db";
}

void PhotoEditor::LoadTimerStart()
{
    connect(&m_LoadTmpTimer, SIGNAL(timeout()), this, SLOT(SlotloadTmpTimeout()));
    m_LoadTmpTimer.setInterval(300);
    m_LoadTmpTimer.start();
}

void PhotoEditor::SetTime(QString time, QString Dbpath, QString datetime)
{
    m_RecordTime = time;
    m_Titlepath = Dbpath;
  //  m_CurrentTimeStamp = datetime;
}

void PhotoEditor::InitUI()
{
    ui->DefectWidget->setVisible(true);
    ui->DefStateTextEdit->setVisible(true);
    ui->DefStateBackupLab->setVisible(true);
    QRegExpValidator* Rule1 = new QRegExpValidator(QRegExp("^[0-9]+$"), this);
    QRegExpValidator* Rule2 = new QRegExpValidator(QRegExp("[^\\\\/:\"<>|?]*"), this);
    ui->TimeText->setValidator(Rule1);
    ui->DefLevelLab->setVisible(Rule1);
    ui->DistanceText->setValidator(new QDoubleValidator(0.0, 9999.99, 3, this));
    ui->DefLengthValue->setValidator(new QDoubleValidator(0.0, 9999.99, 3, this));
    ui->PipeNum->setValidator(Rule2);
    ui->NoDefCBox->setChecked(true);
    ui->FileName->setText(m_CurrentFile.baseName());
    ui->FileStore->setText(m_CurrentFile.absolutePath());
    ui->FileName->setToolTip(m_CurrentFile.baseName());
    ui->FileStore->setToolTip(m_CurrentFile.absolutePath());
    m_PosWidget = new PainterWidget(PainterType::PAINTER_TYPE_POSITION, ui->DefectWidget);
    m_PosWidget->setGeometry(215, 615, 134, 140);

    m_StructuralDefectList<< tr("破裂") << tr("变形") << tr("腐蚀") << tr("错口") << tr("起伏")\
                          << tr("脱节") << tr("接口材料脱落") << tr("支管暗接") << tr("异物穿入") << tr("渗漏");
    m_FunctionalDefectList<< tr("沉积") << tr("结垢") << tr("障碍物") << tr("残墙坝跟") << tr("树根") << tr("浮渣");
}

void PhotoEditor::InitUI_EN(QString p_standard)
{
    ui->DefectWidget->setVisible(false);
    ui->DefStateTextEdit->setVisible(false);
    ui->DefStateBackupLab->setVisible(false);
    m_BottomFormEn = new PhotoFormEn(this);
    m_BottomFormEn->setGeometry(28, 700, 1210, 154);
    m_DefectFormEn = new DefectForm(p_standard, this);
    m_DefectFormEn->setGeometry(1250, 74, 370, 780);
    m_DefectFormEn->SetFileName(m_CurrentFile.fileName(), m_CurrentFile.absolutePath());
}


void PhotoEditor::paintEvent(QPaintEvent *)
{
    if(!m_bUpdate)
        return;

    QPixmap pixmap = m_CurrentPixmap;
    {
        DrawSetting(&pixmap);
    }
    {
        if(widthGaugeStartPntList.isEmpty())
        {
            ui->PhotoLab->setPixmap(pixmap);
            ui->PhotoLab->setScaledContents(true);
            return;
        }
        QPainter painter(&pixmap);
        QPen pen(m_CurrentColor);
        QFont font("Microsoft YaHei", 18);
        pen.setWidth(3);
        painter.setPen(pen);
        painter.setFont(font);
        painter.setRenderHint(QPainter::Antialiasing, true);
        draw_width_gauge_lines(pixmap, painter, m_ScaleX);
    }

}

void PhotoEditor::mousePressEvent(QMouseEvent *event)
{
    if(event->pos().x() > ui->PhotoLab->x() && (event->pos().y() - 64) > ui->PhotoLab->y() &&
        event->pos().x() < (ui->PhotoLab->x() + ui->PhotoLab->width()) &&
        (event->pos().y() - 64 < (ui->PhotoLab->y() + ui->PhotoLab->height())))
    {
        switch(m_PainterMode)
        {
            case 1:
            {
            QPixmap tempPixmap = m_CurrentPixmap;
            laserPoint[0] = laserPoint[1];
            laserPoint[1] = QPoint((event->pos().x() - ui->PhotoLab->x())*m_ScaleX, (event->pos().y() - 84)*m_ScaleY);
            QPainter painter(&tempPixmap);
            QPen pen(m_CurrentColor);
            pen.setWidth(3);
            painter.setPen(pen);
            painter.setRenderHint(QPainter::Antialiasing, true);
            painter.drawEllipse(laserPoint.at(0), 3, 3);
            painter.drawEllipse(laserPoint.at(1), 3, 3);
            painter.drawLine(laserPoint.at(0), laserPoint.at(1));
            ui->PhotoLab->setPixmap(tempPixmap);
            break;
            }
            case 2:
            case 3:
            {
                QPixmap tempPixmap = m_CurrentPixmap;
                if(shapeList.count() > 0)
                {
                    DrawSetting(&tempPixmap);
                }
                QPainter painter(&tempPixmap);
                QPen pen(m_CurrentColor);
                QFont font("Microsoft YaHei", 18);
                pen.setWidth(3);
                painter.setPen(pen);
                painter.setFont(font);
                painter.setRenderHint(QPainter::Antialiasing, true);
                draw_width_gauge_lines(tempPixmap, painter, m_ScaleX);
                if(isFirstPoint == true)
                {
                    isFirstPoint = false;
                    lastColor = m_CurrentColor;
                    widthGaugeEndPnt = widthGaugeStartPnt = QPoint((event->pos().x() - ui->PhotoLab->x())*m_ScaleX, (event->pos().y() - 84)*m_ScaleY);
                    painter.drawEllipse(widthGaugeStartPnt, 3, 3);
                }
                else
                {
                    isFirstPoint = false;
                    widthGaugeStartPnt = widthGaugeEndPnt;
                    lastColor = m_CurrentColor;
                    painter.drawEllipse(widthGaugeStartPnt, 3, 3);
                    widthGaugeEndPnt = QPoint((event->pos().x() - ui->PhotoLab->x())*m_ScaleX, (event->pos().y() - 84)*m_ScaleY);
                    painter.drawEllipse(widthGaugeEndPnt, 3, 3);
                    painter.drawLine(widthGaugeStartPnt, widthGaugeEndPnt);
                    m_CurrentLength.Textvalue = QString::number(int(calculate_width(laserPoint, widthGaugeStartPnt, widthGaugeEndPnt))) + QString("mm");
                    float deltay = widthGaugeStartPnt.y() - widthGaugeEndPnt.y();
                    float deltax = widthGaugeStartPnt.x() - widthGaugeEndPnt.x();
                    float slope =  deltay/deltax;
                    int textX = (widthGaugeStartPnt.x() + widthGaugeEndPnt.x()) / 2;
                    int textY = (widthGaugeStartPnt.y() + widthGaugeEndPnt.y()) / 2;
                    if(slope > 0)
                    {
                        m_CurrentLength.x = textX;
                        m_CurrentLength.y = textY - 10;
                    }
                    else
                    {
                        m_CurrentLength.x = textX - 50;
                        m_CurrentLength.y = textY;
                    }
                     painter.drawText(m_CurrentLength.x, m_CurrentLength.y, m_CurrentLength.Textvalue);
                     ui->RevokeBtn->setVisible(true);
                }
                ui->PhotoLab->setPixmap(tempPixmap);
                break;
            }
            default:
                break;
        }
        //开始绘制图形
        if(bDraw)
        {
             m_bUpdate = true;
             switch(currShapeCode)
             {
             case Shape::Circle:
             {
                 shape =  new Circle;
                 shape->setStart((QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley)));
                 shape->setEnd((QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley)));
                 break;
             }
             case Shape::Line:
             {
                 shape =  new Line;
                 // shape->setStart((event->pos()-QPoint(150,20)) *1.8);
                 //  shape->setEnd((event->pos()-QPoint(150,20)) *1.8);
                 QVector<QPoint>line;
                 _lines.append(line);
                 QVector<QPoint>&last_line = _lines.last();
                 last_line.append((QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley)));
                 shape->SetAllLine(_lines);
                 //   shape->setPointF(event->pos());
                 break;
             }
             case Shape::Rect:
             {
                 shape =  new Rect;
                 shape->setStart(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                 shape->setEnd(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                 break;
             }
             case Shape::Arrowhead:
             {
                 shape =  new Arrowhead;
                 shape->setStart(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                 shape->setEnd(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                 break;
             }
             case Shape::Text:
             {
                 QRect label(150,84,1088,612);
                 if(event->button()==Qt::LeftButton && label.contains(event->pos()))
                 {
                     shape =  new Text;
                     if(pWidget == NULL)
                     {
                         pWidget = new TextEditWidget(ui->PhotoLab);
                     }
                     //当点击进label后此时有两种情况，lineeditwidget为隐藏还是显示
                     //隐藏状态
                     if(!pWidget->isVisible())
                     {
                         //移动到对应的位置并显示,编辑完成后隐藏
                         pWidget->move(event->x() -150,event->y() -84);
                         pWidget->show();

                         connect(pWidget,&TextEditWidget::TextFinished,this,[=](QString text){
                             QPoint pos = pWidget->pos();
                             QRect edit1(pos.x() *scalex + 11,pos.y() *scaley + 9.5,1000,40);
                             shape->setText(text);
                             shape->setFont(pWidget->GetFont());
                             shape->setFontSize(m_size);
                             shape->setRect(edit1);
                             pWidget->hide();
                             pWidget->clear();
                             update();
                         });
                     }
                     else
                     {
                         QPoint pos = pWidget->pos();
                         QRect edit(pos.x()+150,pos.y() + 84,108,25);
                         //因为边框的原因，+9.5
                         QRect edit1(pos.x() *scalex + 11,pos.y() *scaley + 9.5,1000,40);
                         //显示状态,也分两种，如果lineedit没有字，则move
                         if(pWidget->GetText() == NULL)
                         {
                             pWidget->move(event->x() -150,event->y() -84);
                         }
                         else
                         {
                             //有字，失去焦点就关闭
                             QPoint ss = event->pos();
                             //此时点击空白处需要发送编辑完成信号并隐藏
                             if(!edit.contains(event->pos()))
                             {
                                 shape->setText(pWidget->GetText());
                                 QFont aa = pWidget->GetFont();
                                 shape->setFont(pWidget->GetFont());
                                 shape->setFontSize(m_size);
                                 shape->setRect(edit1);
                                 pWidget->hide();
                                 pWidget->clear();
                                 update();
                             }
                         }
                     }
                 }
                 shape->setStart(QPoint((pWidget->pos().x()) * scalex  ,(pWidget->pos().y())*scaley));
                 shape->setEnd(QPoint((pWidget->pos().x()) * scalex  ,(pWidget->pos().y())*scaley));
                 break;
               }
             }
             if(shape != NULL)
             {
                 perm =  false;
                 shapeList<<shape;
                // shapeList1.append(*shape);
             }
             update();
        }
    }
}

void PhotoEditor::mouseMoveEvent(QMouseEvent *event)
{
    if(!m_bUpdate)
        return;
    if(event->pos().x() > ui->PhotoLab->x() && (event->pos().y() - 64) > ui->PhotoLab->y() &&
            event->pos().x() < (ui->PhotoLab->x() + ui->PhotoLab->width()) &&
            (event->pos().y() - 64 < (ui->PhotoLab->y() + ui->PhotoLab->height())))
    {
        if(bDraw)
        {
            switch(currShapeCode)
            {
            case Shape::Line:   //划线
            {
                if(!_lines.size())
                {
                    QVector<QPoint>line;
                    _lines.append(line);
                }
                QVector<QPoint>&last_line = _lines.last();
                last_line.append((QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley)));
                shape->SetAllLine(_lines);
                update();
                break;
            }
            case Shape::Rect:   //画矩形
            {
                shape->setEnd(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                update();
                break;
            }
            case Shape::Circle:   //画圆
            {
                shape->setEnd(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                update();
                break;
            }
            case Shape::Arrowhead:   //画箭头
            {
                shape->setEnd(QPoint((event->pos().x() - 150) * scalex  ,(event->pos().y() -84)*scaley));
                update();
                break;
            }
            case Shape::Text:   //注记
            {
                shape->setEnd(event->pos());
                update();
                break;
            }
            }
            ui->pushButton->show();
        }
        update();
    }
}

void PhotoEditor::mouseReleaseEvent(QMouseEvent *e)
{
    m_bUpdate = false;
    if(e->pos().x() > ui->PhotoLab->x() && (e->pos().y() - 64) > ui->PhotoLab->y() &&
            e->pos().x() < (ui->PhotoLab->x() + ui->PhotoLab->width()) &&
            (e->pos().y() - 64 < (ui->PhotoLab->y() + ui->PhotoLab->height())))
    {
        if(bDraw)
        {
            if(e->button() == Qt::LeftButton)
            {
                switch(currShapeCode)
                {
                case Shape::Line:   //划线
                {
                    QVector<QPoint>&last_line = _lines.last();
                    last_line.append((QPoint((e->pos().x() - 150) * scalex  ,(e->pos().y() -84)*scaley)));
                    shape->SetAllLine(_lines);
                }
                case Shape::Rect:   //画矩形
                {
                    shape->setEnd((QPoint((e->pos().x() - 150) * scalex  ,(e->pos().y() -84)*scaley)));
                    break;
                }
                case Shape::Circle:   //画圆
                {
                    shape->setEnd((QPoint((e->pos().x() - 150) * scalex  ,(e->pos().y() -84)*scaley)));
                    break;
                }
                    update();
                }
            }
        }
    }
}

void PhotoEditor::on_CancelBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void PhotoEditor::on_SaveBtn_clicked()
{
    if(m_Language == "en")
    {
        m_BugInfo.set_video_uid(m_RecordTime.toStdString());
        m_BugInfo.set_id(m_CurrentTimeStamp.toStdString());
        m_BugInfo.set_video_id(m_CurrentVideo.toStdString());
        m_BottomFormEn->GetText(&m_BugInfo);
        m_DefectFormEn->GetText(&m_BugInfo);
    }
    else
        SetBugInfo();
    SaveBug();
    if(shapeList.count() > 0)
    {
        DrawSetting(&m_CurrentPixmap);
    }
    if(widthGaugeStartPnt != QPoint(0, 0) || widthGaugeEndPnt != QPoint(0, 0))
    {
        widthGaugeStartPntList.append(widthGaugeStartPnt);
        widthGaugeEndPntList.append(widthGaugeEndPnt);
        m_LengthList.append(m_CurrentLength);
        lineColorList.append(m_CurrentColor);
    }
    QPainter painter(&m_CurrentPixmap);
    QPen pen(m_CurrentColor);
    QFont font("Microsoft YaHei", 18);
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setFont(font);
    painter.setRenderHint(QPainter::Antialiasing, true);
    draw_width_gauge_lines(m_CurrentPixmap, painter,m_ScaleX);
    m_CurrentPixmap.save(m_CurrentFile.filePath());
    done(QDialog::Accepted);
    close();
}

void PhotoEditor::on_SelectBtn_clicked(bool checked)
{
    AddCurrentLaserPoint();
    m_PainterMode = 0;
    currShapeCode = Shape::Code::Circle;
    bDraw = true;
}

void PhotoEditor::on_DrawLineBtn_clicked(bool checked)
{
    AddCurrentLaserPoint();
    m_PainterMode = 0;
    currShapeCode = Shape::Code::Line;
    bDraw = true;
}

void PhotoEditor::on_ArrowBtn_clicked(bool checked)
{
    AddCurrentLaserPoint();
    m_PainterMode = 0;
    currShapeCode = Shape::Code::Arrowhead;
    bDraw = true;
}

void PhotoEditor::on_TextBtn_clicked(bool checked)
{
    AddCurrentLaserPoint();
    m_PainterMode = 0;
    currShapeCode = Shape::Code::Text;
    bDraw = true;
}

void PhotoEditor::on_SquareBtn_clicked(bool checked)
{
    AddCurrentLaserPoint();
    m_PainterMode = 0;
    currShapeCode = Shape::Code::Rect;
        bDraw = true;
}
void PhotoEditor::on_pushButton_clicked()
{
    //如果有文本编辑框，先隐藏文本编辑框
    if(pWidget != nullptr && pWidget->isVisible())
    {
        pWidget->hide();
    }
    else
    {
        //保留最后一个图形
        m_bUpdate = true;

        if(_lines.size() > 0)
        {
            _lines.removeAt(_lines.size() -1);
        }
        delete shape;
        shape = NULL;
        shapeList.removeLast();
        if(shapeList.size() == 0)
        {
            ui->pushButton->hide();
            return;
        }
    }
    update();
}

void PhotoEditor::onActionclicked(QAction *action)
{
  if(action == pFontColor)
  {
      currShapeCode = Shape::Code::Text;
      bDraw = true;
  }
  else
  {

  }
}

void PhotoEditor::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void PhotoEditor::on_StartPosValue_currentIndexChanged(int index)
{
    m_StartPos = index;
    m_PosWidget->SetPosition(m_StartPos, m_StopPos);
}

void PhotoEditor::on_StopPosValue_currentIndexChanged(int index)
{
    m_StopPos = index;
    m_PosWidget->SetPosition(m_StartPos, m_StopPos);
}

void PhotoEditor::on_FileNameEditBtn_clicked()
{

}

void PhotoEditor::SlotloadTmpTimeout()
{
    if(!m_CurrentFile.exists())
        return;
    m_LoadTmpTimer.stop(); 
    m_CurrentPixmap.load(m_CurrentFile.filePath());
    ui->PhotoLab->setPixmap(m_CurrentPixmap);
    ui->PhotoLab->setScaledContents(true);
    InitLaser();
}

void PhotoEditor::on_NoDefCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        SelectBugType(DEFECT_TYPE_NO);
    }
}

void PhotoEditor::on_StructuralDefCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        SelectBugType(DEFECT_TYPE_STR);
    }
}

void PhotoEditor::on_FuncDefCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        SelectBugType(DEFECT_TYPE_FUN);
    }
}

void PhotoEditor::InitLaser()
{
    m_CurrentColor = Qt::red;
    laserPoint.append(QPoint(m_CurrentPixmap.width() / 2, m_CurrentPixmap.height() / 2));
    laserPoint.append(QPoint(m_CurrentPixmap.width() / 2 + 30, m_CurrentPixmap.height() / 2 + 30));
    ui->LaserPointerBtn->setToolTip(tr("激光标定"));
    ui->InsertLineBtn->setToolTip(tr("新建激光测宽"));
    ui->LineBtn->setToolTip(tr("激光测宽"));
    m_ScaleX = m_CurrentPixmap.width() / 1088.0;
    m_ScaleY = m_CurrentPixmap.height() / 612.0;
}

void PhotoEditor::on_LaserPointerBtn_clicked(bool checked)
{
    bDraw = false;
    if(!checked || m_PainterMode == 1)
        return;
    m_PainterMode = 1;
    QPixmap tempPixmap = m_CurrentPixmap;
    QPainter painter(&tempPixmap);
    QPen pen(m_CurrentColor);
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.drawEllipse(laserPoint.at(0), 2, 2);
    painter.drawEllipse(laserPoint.at(1), 2, 2);
    painter.drawLine(laserPoint.at(0), laserPoint.at(1));
    ui->PhotoLab->setPixmap(tempPixmap);
}

void PhotoEditor::on_InsertLineBtn_clicked()
{
    bDraw = false;
    if(m_PainterMode != 2)
        return;
    AddCurrentLaserPoint();
//    QPixmap tempPixmap = m_CurrentPixmap;
//    QPainter painter(&tempPixmap);
//    QPen pen(lastColor);
//    QFont font("Microsoft YaHei", 10);
//    pen.setWidth(2);
//    painter.setPen(pen);
//    painter.setFont(font);
//    painter.setRenderHint(QPainter::Antialiasing, true);
//    isFirstPoint = true;
//    draw_width_gauge_lines(tempPixmap, painter, m_Scale);
    widthGaugeStartPnt = QPoint(0, 0);
    widthGaugeEndPnt = QPoint(0, 0);
}

void PhotoEditor::on_LineBtn_clicked(bool checked)
{
    bDraw = false;
    if(!checked || m_PainterMode == 2)
        return;
    m_PainterMode = 2;
    QPixmap tempPixmap = m_CurrentPixmap;
    if(shapeList.count() > 0)
    {
        DrawSetting(&tempPixmap);
    }
    QPainter painter(&tempPixmap);
    QPen pen;
    pen.setWidth(3);
    pen.setColor(lastColor);
    painter.setPen(pen);
    QFont font("Microsoft YaHei", 18);
    painter.setFont(font);
    draw_width_gauge_lines(tempPixmap, painter, m_ScaleX);
    if(isFirstPoint == true)
    {
        if(widthGaugeEndPnt != QPoint(0, 0))
        {
            painter.drawEllipse(widthGaugeStartPnt, 3, 3);
        }
    }
    else
    {
        if(widthGaugeStartPnt != widthGaugeEndPnt)
        {
            painter.drawEllipse(widthGaugeStartPnt, 3, 3);
            painter.drawEllipse(widthGaugeEndPnt, 3, 3);
            painter.drawLine(widthGaugeStartPnt, widthGaugeEndPnt);
            QString text = QString::number(int(calculate_width(laserPoint, widthGaugeStartPnt, widthGaugeEndPnt)))+QString("mm");
            float deltay = widthGaugeStartPnt.y() - widthGaugeEndPnt.y();
            float deltax = widthGaugeStartPnt.x() - widthGaugeEndPnt.x();
            float slope =  deltay / deltax;
            int textX = (widthGaugeStartPnt.x() + widthGaugeEndPnt.x()) / 2;
            int textY = (widthGaugeStartPnt.y() + widthGaugeEndPnt.y()) / 2;
            if(slope > 0)
            {
                m_CurrentLength.x = textX;
                m_CurrentLength.y = textY - 10;
            }
            else
            {
                m_CurrentLength.x = textX - 50;
                m_CurrentLength.y = textY;
            }
            painter.drawText(m_CurrentLength.x, m_CurrentLength.y, m_CurrentLength.Textvalue);
        }
        else
        {
            painter.drawEllipse(widthGaugeStartPnt, 3, 3);
        }
    }
    ui->PhotoLab->setPixmap(tempPixmap);
    //ui->PhotoLab->setScaledContents(true);
}

float PhotoEditor::calculate_width(QList<QPoint> laserPnt,QPoint startPoint,QPoint endPoint)
{
    float LaserAbsX = fabs(laserPnt.at(1).x()-laserPnt.at(0).x());
    float LaserAbsY = fabs(laserPnt.at(1).y()-laserPnt.at(0).y());
    float laserpix =  sqrt(LaserAbsX*LaserAbsX + LaserAbsY*LaserAbsY);

    float absX = fabs(startPoint.x()-endPoint.x());
    float absY = fabs(startPoint.y()-endPoint.y());
    float pix =  sqrt(absX*absX + absY*absY);
    return (pix/laserpix*75);
}

void PhotoEditor::draw_width_gauge_lines(QPixmap &tempPix, QPainter &painter, float scale)
{
    painter.setRenderHint(QPainter::Antialiasing, true);
    if(!widthGaugeStartPntList.isEmpty())
    {
        for(int idx = 0;idx < widthGaugeStartPntList.length(); idx++)
        {
            QPoint startPoint,endPoint;
            startPoint  = widthGaugeStartPntList.at(idx);
            endPoint    = widthGaugeEndPntList.at(idx);
            painter.drawEllipse(startPoint, 3, 3);
            painter.drawEllipse(endPoint, 3, 3);
            painter.drawLine(startPoint, endPoint);
            painter.drawText(m_LengthList.at(idx).x, m_LengthList.at(idx).y, m_LengthList.at(idx).Textvalue);
            ui->PhotoLab->setPixmap(tempPix);
        }
    }
}

int PhotoEditor::ReadBug()
{
    QFileInfo DBfile(m_DBpath);
    if(!DBfile.isFile())
        return -1;
    int dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_DBpath.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        int len = 1024;
        int ret = SROD_PV_QueryBug(dbType, m_CurrentFile.fileName().toStdString().c_str(), buf, &len);
        if(ret != 0)
            return ret;
        PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(m_BugInfo, buf, len);
        SROD_PV_UninitDataService();
    }
    return 0;
}

int PhotoEditor::SaveBug()
{
      std::string ff = m_BugInfo.image_id();
    QFileInfo DBfile(m_DBpath);
    if(!DBfile.isFile())
        return -1;
    int dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_DBpath.toStdString().c_str()) == 0 && SROD_PV_InitTitleService(m_Titlepath.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        char inBuf[1024] = {0};
        int len = 1024;
        int nRet;
        int tempLen = m_BugInfo.ByteSizeLong();
        m_BugInfo.SerializeToArray(inBuf, len);
    //    SROD_PV_InsertBugOther( inBuf, tempLen);
        std::string ff = m_BugInfo.image_id();
        if(SROD_PV_QueryBug(dbType, m_BugInfo.image_id().c_str(), buf, &len) == 0)
            nRet = SROD_PV_UpdateBug(dbType, inBuf, tempLen);
        else
            nRet = SROD_PV_InsertBug(dbType, inBuf, tempLen);
          //在总表中操作
        if(SROD_PV_QueryBugOther(m_BugInfo.image_id().c_str(), buf, &len) == 0)
            nRet = SROD_PV_UpdateBugOther(inBuf, tempLen);
        else
            nRet = SROD_PV_InsertBugOther(inBuf, tempLen);
        SROD_PV_UninitDataService();

        return nRet;
    }
    return -1;
}

void PhotoEditor::test()
{
//    QString path = m_CurrentFile.absolutePath();
//    QStringList list = path.split("/");
//    m_DBpath = path + "/" + list.at(list.size() - 1) + ".db";
//    if(ReadBug() == 0)
//    {
//        if(m_Language == "en")
//        {
//            m_DefectFormEn->InitText(&m_BugInfo);
//            m_BottomFormEn->InitText(&m_BugInfo);
//        }
//        else
//            GetBugInfo();
//    }
//  m_DefectFormEn->NodefectBtn
   // ui->StructuralDefCBox->setChecked(true);
}

int PhotoEditor::DeleteBug()
{
    QFileInfo DBfile(m_DBpath);
    if(!DBfile.isFile())
        return -1;
    int dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_DBpath.toStdString().c_str()) == 0)
    {
        int nRet = SROD_PV_DeleteBug(dbType, m_BugInfo.image_id().c_str());
        SROD_PV_UninitDataService();
        return nRet;
    }
    return -1;
}

void PhotoEditor::SetBugInfo()
{
    std::string type;
    int time = 0;
    if(m_DefectType == DEFECT_TYPE_NO)
        type = "无缺陷";
    else if(m_DefectType == DEFECT_TYPE_STR)
        type = "结构性缺陷";
    else if(m_DefectType ==DEFECT_TYPE_FUN)
        type = "功能性缺陷";
    int BugPos = ui->StartPosValue->currentIndex() * 100 + ui->StopPosValue->currentIndex();
    QStringList timelist = ui->TimeText->text().split(":");
    for(int i = 0; i < timelist.length(); i++)
    {
        time += timelist.at(i).toInt() * qPow(60, (2 - i));
    }
    qint64 updateTime = QDateTime::currentMSecsSinceEpoch();
    m_BugInfo.set_video_id(m_CurrentVideo.toStdString());
    m_BugInfo.set_image_id(m_CurrentFile.fileName().toStdString()); 
    m_BugInfo.set_pipenumber(ui->PipeNum->text().toStdString());
    m_BugInfo.set_time_in_video(time);
    m_BugInfo.set_type(type);
    m_BugInfo.set_name(ui->DefNameCBox->currentText().toStdString());
    m_BugInfo.set_level(ui->DefLevelCBox->currentIndex() + 1);
    m_BugInfo.set_length(ui->DefLengthValue->text().toFloat());
    m_BugInfo.set_clock_description(BugPos);
    m_BugInfo.set_remark(ui->DefStateTextEdit->toPlainText().toStdString());
    m_BugInfo.set_distance(ui->DistanceText->text().toDouble());
    m_BugInfo.set_updated_ts(updateTime);
    m_BugInfo.set_video_uid(m_RecordTime.toStdString());
    m_BugInfo.set_id(m_CurrentTimeStamp.toStdString());
    m_BugInfo.set_image_path(ui->FileStore->text().toStdString());
}

void PhotoEditor::GetBugInfo()
{
    int level = 0;
    int BugPos = m_BugInfo.clock_description();
    int idx = -1;
    QString remark = m_BugInfo.remark().c_str();
    ui->DistanceText->setText(QString::number(m_BugInfo.distance(), 'f', 3));
    ui->TimeText->setText(GetStringTime(m_BugInfo.time_in_video()));
    ui->PipeNum->setText(m_BugInfo.pipenumber().c_str());
    ui->DefLengthValue->setText(QString::number(m_BugInfo.length(), 'f', 3));
    if(m_BugInfo.type() == "无缺陷")
    {
        ui->NoDefCBox->setChecked(true);
    }
    else if(m_BugInfo.type() == "结构性缺陷")
    {
        ui->StructuralDefCBox->setChecked(true);
        if(m_BugInfo.name() == "破裂")
            idx = 0;
        else if(m_BugInfo.name() == "变形")
            idx = 1;
        else if(m_BugInfo.name() == "腐蚀")
            idx = 2;
        else if(m_BugInfo.name() == "错口")
            idx = 3;
        else if(m_BugInfo.name() == "起伏")
            idx = 4;
        else if(m_BugInfo.name() == "脱节")
            idx = 5;
        else if(m_BugInfo.name() == "接口材料脱落")
            idx = 6;
        else if(m_BugInfo.name() == "支管暗接")
            idx = 7;
        else if(m_BugInfo.name() == "异物穿入")
            idx = 8;
        else if(m_BugInfo.name() == "渗漏")
            idx = 9;
        level = m_BugInfo.level();
    }
    else if(m_BugInfo.type() == "功能性缺陷")
    {
        ui->FuncDefCBox->setChecked(true);
        if(m_BugInfo.name() == "沉积")
            idx = 0;
        if(m_BugInfo.name() == "结垢")
            idx = 1;
        if(m_BugInfo.name() == "障碍物")
            idx = 2;
        if(m_BugInfo.name() == "残墙坝跟")
            idx = 3;
        if(m_BugInfo.name() == "树根")
            idx = 4;
        if(m_BugInfo.name() == "浮渣")
            idx = 5;
        level = m_BugInfo.level();
    }
    int stopPos = BugPos % 100;
    int startPos = (BugPos - stopPos) / 100;
    ui->DefNameCBox->setCurrentIndex(idx);
    ui->DefLevelCBox->setCurrentIndex(level - 1);
    ui->StartPosValue->setCurrentIndex(startPos);
    ui->StopPosValue->setCurrentIndex(stopPos);
    ui->DefStateTextEdit->setText(remark); 
}

void PhotoEditor::SelectBugType(int p_type)
{
    bool b1, b2, b3;
    b1 = b2 = b3 = false;
    m_DefectType = p_type;
    ui->DefLevelCBox->clear();
    ui->DefNameCBox->clear();
    ui->DefStateTextEdit->clear();
    if(p_type == DEFECT_TYPE_NO)
    {
        b1 = true;
        ui->DefLengthValue->clear();
    }
    else if(p_type == DEFECT_TYPE_STR)
    {
        b2 = true;
        ui->DefNameCBox->addItems(m_StructuralDefectList);
    }
    else if(p_type == DEFECT_TYPE_FUN)
    {
        b3 = true;
        ui->DefNameCBox->addItems(m_FunctionalDefectList);
    }
    ui->NoDefCBox->setEnabled(!b1);
    ui->NoDefCBox->setChecked(b1);
    ui->StructuralDefCBox->setEnabled(!b2);
    ui->StructuralDefCBox->setChecked(b2);
    ui->FuncDefCBox->setEnabled(!b3);
    ui->FuncDefCBox->setChecked(b3);
}

void PhotoEditor::AddCurrentLaserPoint()
{
    if((widthGaugeStartPnt != QPoint(0, 0)) && (widthGaugeEndPnt != QPoint(0, 0)) && (widthGaugeStartPnt != widthGaugeEndPnt))
    {
        if(widthGaugeStartPntList.count() >= 10)
        {
            widthGaugeStartPntList.pop_front();
            widthGaugeEndPntList.pop_front();
            lineColorList.pop_front();
            m_LengthList.pop_front();
        }
         widthGaugeStartPntList.append(widthGaugeStartPnt);
         widthGaugeEndPntList.append(widthGaugeEndPnt);
         widthGaugeStartPnt = widthGaugeEndPnt = QPoint(0, 0);
         lineColorList.append(lastColor);
         m_LengthList.append(m_CurrentLength);
    }
}

void PhotoEditor::DrawSetting(QPixmap* p_pix)
{
    QPainter painter(p_pix);
    //m_pixmap.fill(Qt::transparent);
    QPen pen(m_CurrentColor);
    pen.setWidth(5);
    painter.setPen(pen);
    foreach(Shape * shape, shapeList)
    {
        shape->paint(painter);
    }
    //绘制当前的线条
    if(shape && bDraw)
    {
        shape->paint(painter);
    }
}

void PhotoEditor::InitText()
{
    //给文字按钮加入下拉菜单
    pMenu = new QMenu(this);
    pFontColor = new QAction(tr("开始绘制"),this);
    pFontSize = new QAction(tr("字体大小"),this);
    pMenu->addAction(pFontColor);
    QMenu * pSizeMenu = pMenu->addMenu(tr("字体大小"));
    //添加字号
    for (int i = 16;i < 25;i = i+2)
    {
        QAction * action = new QAction(QString::number(i),this);
        pSizeMenu->addAction(action);
        //子菜单关联函数
        connect(action,&QAction::triggered,this,[=](){
             m_size = action->text().toInt();
        });//设置尺寸
    }
   // pMenu->addAction(pFontSize);
    pMenu->addSeparator();

    pMenu->setWindowFlags(pMenu->windowFlags() | Qt::FramelessWindowHint);
    pMenu->setAttribute(Qt::WA_TranslucentBackground);
    pMenu->setStyleSheet(" QMenu {border-radius:5px;font-family:'Microsoft Yahei';font-size:14px;color:#000000;}"
                            " QMenu::item {height:30px; width:100px;padding-left:20px;border: 1px solid none;}"
                            "QMenu::item:selected {background-color:rgb(0,120,215);\
                            padding-left:20px;border: 1px solid rgb(65,173,255);}");

    ui->TextBtn->setMenu(pMenu);
    connect(pMenu, &QMenu::triggered, this, &PhotoEditor::onActionclicked);


}

void PhotoEditor::on_DefNameCBox_currentIndexChanged(int index)
{
    int nLevels = 0;
    if(ui->StructuralDefCBox->isChecked())
    {
        switch(index)
        {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 9:
                nLevels = 4;
                break;
            case 2:
            case 7:
            case 8:
                nLevels = 3;
                break;
            case 6:
                nLevels = 2;
                break;

            default:
                nLevels = 0;
                break;
        }
    }
    else if(ui->FuncDefCBox->isChecked())
    {
        switch(index)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                nLevels = 4;
                break;
            case 5:
                nLevels = 3;
                break;
            default:
                nLevels = 0;
                break;
        }
    }
    int currCnt = ui->DefLevelCBox->count();
    if(nLevels == currCnt)
    {
        ui->DefLevelCBox->setCurrentIndex(0);
        on_DefLevelCBox_currentIndexChanged(0);
        return;
    }
    if(currCnt > nLevels)
    {
        while(currCnt - nLevels > 0)
        {
            ui->DefLevelCBox->removeItem(currCnt - 1);
            currCnt--;
        }
    }
    else
    {
        while(nLevels - currCnt > 0)
        {
            ui->DefLevelCBox->addItem(QString::number(currCnt + 1));
            currCnt++;
        }
    }
    ui->DefLevelCBox->setCurrentIndex(0);
    on_DefLevelCBox_currentIndexChanged(0);
}

void PhotoEditor::on_DefLevelCBox_currentIndexChanged(int index)
{
    ui->DefStateTextEdit->clear();
    if(index == -1)
        return;
    QString strCxt;
    if(m_DefectType == DEFECT_TYPE_STR)
    {
        switch(ui->DefNameCBox->currentIndex())
        {
        case 0:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("破裂（裂痕）。在管壁上可见细裂痕。由细裂缝处冒出少量沉积物。");
                break;
            case 1:
                strCxt = tr("破裂（裂口）。破裂处已形成明显间隙，但管道的形状未受影响且破裂处无脱落。");
                break;
            case 2:
                strCxt = tr("破裂（破碎）。（1）管壁材料移位或脱落处所剩碎片的环向覆盖范围小于弧长60度。（2）变形小于管道直径的15%（刚性管）。");
                break;
            case 3:
                strCxt = tr("破裂（坍塌）。（1）变形大于管道直径的15%。（2）或管道材料裂痕、裂口或破碎处边缘环向覆盖范围大于弧长60度。（3）管壁材料发生脱落的环向范围大于弧长60度。");
                break;
            default:
                break;
            }
            break;
        }
        case 1:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("变形（<5%）。变形小于管道直径的5%。");
                break;
            case 1:
                strCxt = tr("变形（5~15%）。变形为管道直径的5~15%。");
                break;
            case 2:
                strCxt = tr("变形（15~25%）。变形为管道直径的15~25%。");
                break;
            case 3:
                strCxt = tr("变形（>25%）。变形大于管道直径的25%。");
                break;
            default:
                break;
            }
            break;
        }
        case 2:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("腐蚀（轻度腐蚀）。表面轻微剥落，管壁出现凹凸面。");
                break;
            case 1:
                strCxt = tr("腐蚀（中度腐蚀）。表面剥落显露卵石或钢筋。");
                break;
            case 2:
                strCxt = tr("腐蚀（重度腐蚀）。卵石或钢筋完全显露。");
                break;
            default:
                break;
            }
            break;
        }
        case 3:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("错口（轻度错位）。错位距离少于管壁厚度1/2。");
                break;
            case 1:
                strCxt = tr("错口（中度错位）。错位距离在管壁厚度1/2及1之间。");
                break;
            case 2:
                strCxt = tr("错口（严重错位）。错位距离为管壁厚度1至2倍。");
                break;
            case 3:
                strCxt = tr("错口（重大错位）。错位距离为管壁厚度2倍以上。");
                break;
            default:
                break;
            }
            break;
        }
        case 4:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("起伏（≤20%）。起伏高/管径≤20%。");
                break;
            case 1:
                strCxt = tr("起伏（20~35%）。20%<起伏高/管径≤35%。");
                break;
            case 2:
                strCxt = tr("起伏（35~50%）。35%<起伏高/管径≤50%。");
                break;
            case 3:
                strCxt = tr("起伏（>50%）。起伏高/管径>50%。");
                break;
            default:
                break;
            }
            break;
        }
        case 5:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("脱节（轻度脱节）。管道端部有少量泥土挤入。");
                break;
            case 1:
                strCxt = tr("脱节（中度脱节）。脱节距离≤20mm。");
                break;
            case 2:
                strCxt = tr("脱节（重度脱节）。20mm<脱节距离<50mm。");
                break;
            case 3:
                strCxt = tr("脱节（严重脱节）。脱节距离≥50mm。");
                break;
            default:
                break;
            }
            break;
        }
        case 6:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("接口材料脱落（1级）。接口材料在管道内水平方向中心线上部可见。");
                break;
            case 1:
                strCxt = tr("接口材料脱落（2级）。接口材料在管道内水平方向中心线下部可见。");
                break;
            default:
                break;
            }
            break;
        }
        case 7:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("支管暗接（1级支管暗接）。支管进入主管内的长度小于主管直径10%。");
                break;
            case 1:
                strCxt = tr("支管暗接（2级支管暗接）。支管进入主管内的长度在主管直径10~20%之间。");
                break;
            case 2:
                strCxt = tr("支管暗接（3级支管暗接）。支管进入主管内的长度大于主管直径20%。");
                break;
            default:
                break;
            }
            break;
        }
        case 8:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("异物穿入（1级异物穿入）。异物在管道内水平中心线的上方，且占用过水断面小于10%。");
                break;
            case 1:
                strCxt = tr("异物穿入（2级异物穿入）。异物在管道内水平中心线的下方，且占用过水断面小于10%。");
                break;
            case 2:
                strCxt = tr("异物穿入（3级异物穿入）。异物在管道内水平中心线的下方，且占用过水断面大于10%。");
                break;
            default:
                break;
            }
            break;
        }
        case 9:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("渗漏（滴漏）。水持续从缺陷点滴出，沿管壁流动。");
                break;
            case 1:
                strCxt = tr("渗漏（线漏）。水持续从缺陷点流出，并脱离管壁流动。");
                break;
            case 2:
                strCxt = tr("渗漏（涌漏）。水从缺陷点涌出，涌漏水面的面积不大于管道断面的1/3。");
                break;
            case 3:
                strCxt = tr("渗漏（喷漏）。水从缺陷点大量涌出或喷出，涌漏水面的面积大于管道断面的1/3。");
                break;
            default:
                break;
            }
            break;
        }
        default:
            break;
        }
    }
    else if(m_DefectType == DEFECT_TYPE_FUN)
    {
        switch(ui->DefNameCBox->currentIndex())
        {
        case 0:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("沉积（1级）。沉积物厚度<管径的20%，且为软质。");
                break;
            case 1:
                strCxt = tr("沉积（2级）。管径的30%<沉积物厚度<管径的40%。");
                break;
            case 2:
                strCxt = tr("沉积（3级）。管径的40%<沉积物厚度<管径的50%。");
                break;
            case 3:
                strCxt = tr("沉积（4级）。沉积物厚度>管径的50%。");
                break;
            default:
                break;
            }
            break;
        }
        case 1:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("结垢（1级）。硬质结垢造成的过水断面损失不大于15%；软质结垢造成的过水断面损失在15~25%。");
                break;
            case 1:
                strCxt = tr("结垢（2级）。硬质结垢造成的过水断面损失在15~25%；软质结垢造成的过水断面损失在25~50%。");
                break;
            case 2:
                strCxt = tr("结垢（3级）。硬质结垢造成的过水断面损失在25~50%；软质结垢造成的过水断面损失在50~80%。");
                break;
            case 3:
                strCxt = tr("结垢（4级）。硬质结垢造成的过水断面损失大于50%；软质结垢造成的过水断面损失大于80%。");
                break;
            default:
                break;
            }
            break;
        }
        case 2:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("障碍物（1级）。过水断面损失不大于15%。");
                break;
            case 1:
                strCxt = tr("障碍物（2级）。过水断面损失在15~25%之间。");
                break;
            case 2:
                strCxt = tr("障碍物（3级）。过水断面损失在25~50%之间。");
                break;
            case 3:
                strCxt = tr("障碍物（4级）。过水断面损失大于50%。");
                break;
            default:
                break;
            }
            break;
        }
        case 3:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("残墙坝跟（1级）。过水断面损失不大于15%。");
                break;
            case 1:
                strCxt = tr("残墙坝跟（2级）。过水断面损失在15~25%之间。");
                break;
            case 2:
                strCxt = tr("残墙坝跟（3级）。过水断面损失在25~50%之间。");
                break;
            case 3:
                strCxt = tr("残墙坝跟（4级）。过水断面损失大于50%。");
                break;
            default:
                break;
            }
            break;
        }
        case 4:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("树根（1级）。过水断面损失不大于15%。");
                break;
            case 1:
                strCxt = tr("树根（2级）。过水断面损失在15~25%之间。");
                break;
            case 2:
                strCxt = tr("树根（3级）。过水断面损失在25~50%之间。");
                break;
            case 3:
                strCxt = tr("树根（4级）。过水断面损失大于50%。");
                break;
            default:
                break;
            }
            break;
        }
        case 5:
        {
            switch(index)
            {
            case 0:
                strCxt = tr("浮渣（1级）。零星的漂浮物，漂浮物占水面面积不大于30%。");
                break;
            case 1:
                strCxt = tr("浮渣（2级）。较多的漂浮物，漂浮物占水面面积30~60%。");
                break;
            case 2:
                strCxt = tr("浮渣（3级）。大量的漂浮物，漂浮物占水面面积大于60%。");
                break;
            default:
                break;
            }
            break;
        }
        default:
            break;
        }
    }
    ui->DefStateTextEdit->setText(strCxt);
}

void PhotoEditor::on_RevokeBtn_clicked()
{
    QPixmap tempPix = m_CurrentPixmap;
    if(shapeList.count() > 0)
    {
        DrawSetting(&tempPix);
    }
    if(widthGaugeStartPntList.count() <= 0)
    {
        widthGaugeStartPnt = QPoint(0, 0);
        widthGaugeEndPnt = QPoint(0, 0);
        ui->PhotoLab->setPixmap(tempPix);
        ui->RevokeBtn->setVisible(false);
    }
    else
    {
        QPainter painter(&tempPix);
        QPen pen(m_CurrentColor);
        QFont font("Microsoft YaHei", 18);
        pen.setWidth(3);
        painter.setPen(pen);
        painter.setFont(font);
        painter.setRenderHint(QPainter::Antialiasing, true);
        if(widthGaugeStartPnt != QPoint(0, 0) || widthGaugeEndPnt != QPoint(0, 0))
        {
            draw_width_gauge_lines(tempPix, painter, m_ScaleX);
            widthGaugeStartPnt = QPoint(0, 0);
            widthGaugeEndPnt = QPoint(0, 0);
        }
        else
        {
            widthGaugeStartPntList.pop_back();
            widthGaugeEndPntList.pop_back();
            m_LengthList.pop_back();
            lineColorList.pop_back();
            if(widthGaugeStartPntList.count() <= 0)
            {
                widthGaugeStartPnt = QPoint(0, 0);
                widthGaugeEndPnt = QPoint(0, 0);
                ui->PhotoLab->setPixmap(tempPix);
                ui->RevokeBtn->setVisible(false);
            }
            else
                draw_width_gauge_lines(tempPix, painter, m_ScaleX);
        }
    }
}
