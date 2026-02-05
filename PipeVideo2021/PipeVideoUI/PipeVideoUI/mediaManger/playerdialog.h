#ifndef PLAYRTDIALOG_H
#define PLAYRTDIALOG_H

#include <QDialog>
#include <QFileInfoList>
#include <QListWidgetItem>
#include "SrodPlaybackDefine.pb.h"
#include "QTimer"
#include <QString>
#include <qstringliteral.h>
#include <QKeyEvent>
#include "SrodPipeVideoDefine.pb.h"
#include <QThread>
#include <warningdialog.h>

namespace Ui {
class PlayerDialog;
}

class PlayerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PlayerDialog(QFileInfoList p_Filelist, QString p_name, QList<QPixmap*>* p_pixmap, QList<long long>* p_dura, int index,QWidget *parent = nullptr);
    ~PlayerDialog();

    void UpdateStatus(void* p_buf, int p_len);
    void SetDefectInfo(QString p_language, QString p_standard);

public slots:
    void SlotImageClick(int p_time);
    void SlotPlayBtnState(bool p_state);
    void SlotEnableDoubleclick();

    void SlotTest(int pp);

protected:
    void keyPressEvent(QKeyEvent *p_event);
    void run();

private slots:
    void on_PlayBtn_clicked(bool checked);
    void on_StopBtn_clicked();
    void on_VideoSlider_valueChanged(int value);
    void on_SoundBtn_clicked(bool checked);
    void on_FullBtn_clicked(bool checked);
    void on_PackupBtn_clicked();
    void on_ListBtn_clicked(bool checked);
    void on_CloseBtn_clicked();
    void on_VideoListWidget_doubleClicked(const QModelIndex &index);
    void SlotFirstPlay();
    void on_SpeedBtn_clicked();
    void on_CropBtn_clicked();
    void on_TestBtn_clicked();
    void on_ReportBtn_clicked();
    void on_SlopeBtn_clicked();

private:
    void InitPlayList();
    QWidget* CreateItem(QPixmap* p_Image, QFileInfo p_Fileinfo, QString p_Duration, bool p_selected);
    int StartPlay(const QString p_FilePath);
    int StopPlay();
    int PlayCtrl(Srod::Playback::PLAYBACK_CTRL_TYPE p_Type, int p_Value);
    void InitImageList(const QFileInfo p_info, int p_idx);
    void ClearVideoList();
    void SetImageUI(int p_idx, bool p_state);
    void SetUiVisible(bool p_state);

signals:
    void SigPlayBtnState(bool p_state);
    void UpdatePlayStatus(void* p_buf, int p_len);
    void SigRecordCrop(QString filepath);

private:
    Ui::PlayerDialog *ui;

    QFileInfoList m_Filelist;
    QList<QWidget*> m_ItemList;
    QList<QPixmap*>* m_PixmapMap;
    QList<long long>* m_DurationMap;
    int m_CurrIdx;
    int m_Player;
    QTimer* m_FirstPlay;
    QString m_FirstPlayFile;
    uint m_LastPlayTime;
    int m_LastSlider;
    Srod::Playback::PLAYBACK_STATE m_PlayState;
    int m_CurrentSpeed;
    QMap<int, QList<QWidget*>*> m_ImageMap;
    QList<long long> m_DurationList;
    QString m_Language;
    QString m_Standard;
    QTimer* m_DoubleclickTimer;
    QString m_Dbpath;
    Srod::PipeVideo::Bug m_BugInfo;
    QMap<QString,Srod::PipeVideo::Bug> m_DefectInfo;
    QPixmap * m_currentPix; //当前视频的第一帧
    WarningDialog * m_Dialog;
    int cc = 0;
    QTimer *timer;
    int m_index = 0;
};

#endif // PLAYRTDIALOG_H
