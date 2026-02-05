#ifndef MEDIAMANAGER_H
#define MEDIAMANAGER_H

#include <QDialog>
#include <QFileInfo>
#include <QCheckBox>
#include <QListWidgetItem>
#include "mediaitem.h"
#include <QKeyEvent>
#include <QThread>
#include <QMutex>
#include "medialoadthread.h"
#include "photoeditor.h"
#include "playerdialog.h"

enum PAGETYPE{
    PAGE_UNKNOW = 0,
    PAGE_VIDEO,
    PAGE_IMAGE
};

namespace Ui {
class MediaManager;
}

class MediaManager : public QDialog
{
    Q_OBJECT

public:
    explicit MediaManager(QString p_path, QWidget *parent = 0);
    ~MediaManager();
    void SetDefectInfo(QString p_language, QString p_standard);
//    void AddVideoItem(mediaItem* p_obj, const QFileInfo p_name);
//    void AddVideoItemAgain(QPixmap *p_pix, const QFileInfo p_name, mediaItem* p_obj);
//    void AddImageItem(mediaItem* p_obj, const QFileInfo p_name);

protected:
    void keyPressEvent(QKeyEvent *p_event);

public slots:
    void SlotSetVideoItem(QPixmap* p_pix, quint64 p_dura);
    void SlotVideoButtonOn(int p_Row, int p_Btn, QString p_name);
    void SlotImageButtonOn(int p_Row, int p_Btn, QString p_name);
   // void SlotAddVideoFinish(QPixmap* p_pix, quint64 p_dura);
  //  void SlotAddImageFinish();
     void SlotAddVideoFinish(mediaItem* currentitem,QPixmap* p_pix,QFileInfo p_name);
     void SlotAddImageFinish(mediaItem* p_obj, QFileInfo p_name, QPixmap map);
     void SlotQuit();
     void SlotQuit1();
     void SlotAddImage(QString Imagepath);

private slots:
    void on_SwitchVideoDataBtn_clicked(bool checked);
    void on_SwitchPhotoDataBtn_clicked(bool checked);
    void on_CloseBtn_clicked();
    void on_AllCheck_stateChanged(int arg1);
    void on_ResetBtn_clicked();
    void on_VideoDataList_currentRowChanged(int currentRow);
    void on_ImageDataList_currentRowChanged(int currentRow);
    void on_SearchBtn_clicked();
    void on_AllDeleteBtn_clicked();
    void on_DateBtn_clicked();
    void on_calendarWidget_activated(const QDate &date);
    void on_VideoSortWayCBox_activated(int index);
    void on_SortWayComboBox_activated(int index);

private:
    void InitUi();
    void LoadPath(QString p_rootPath);
    void addListData();
    int  DeleteBugDB(QString p_db, QString p_name);
    void ClearAllItems(int p_type = 0);
    void AddVideoData(const QFileInfoList& p_info);
    void AddImageData(const QFileInfoList& p_info);
//    void SyncButton(bool p_sync);
    void SortFileList(int p_type);
    int FileCount(int p_type, QString p_path, QFileInfoList* p_list);

signals:
    void SigVideoRowChanged(int p_Row);
    void SigVideoAllChanged(int p_Checked);
    void SigVideoRowUpdate(int *p_Row, int p_len);
    void SigImageRowChanged(int p_Row);
    void SigImageAllChanged(int p_Checked);
    void SigImageRowUpdate(int *p_Row, int p_len);

    void SigAddVideoItem(const QFileInfo &p_name, void* p_user);
    void SigAddVideoItemAgain(QPixmap *p_pix, const QFileInfo &p_name, void* p_user);
    void SigAddImageItem(const QFileInfo &p_name, void* p_user);

    void SigAddVideoFinish(QPixmap* p_pix, quint64 p_dura);
    void SigAddImageFinish();

private:
    Ui::MediaManager *ui;
    QString m_RootPath;
    QFileInfoList m_VideoList;
    QFileInfoList m_ImageList;
    QList<mediaItem*> m_VideoItmeList;
    QList<mediaItem*> m_ImageItmeList;
    int m_VideoCount[1024];
    int m_ImageCount[1024];
    int m_CurrentPage;
    QList<QPixmap*> m_PixList;
    QList<QPixmap*> m_AgainPix;
    QList<long long> m_VideoDuraList;
    int m_ImageSortWay;
    int m_VideoSortWay;
    QString m_ImageSearch;
    QString m_VideoSearch;
    QString m_ImageCalendar;
    QString m_VideoCalendar;
    QTimer *m_pResetTimer;
    MediaLoadThread *m_MediaLoadObj;
    QThread *m_LoadThread;
    quint64 m_Duration;
//    int m_ImageFinishCnt;
//    int m_VideoFinishCnt;
//    QTimer* m_QuitTimer;
//    bool m_VideoAddOver;
//    bool m_ImageAddOver;
//    int m_CurrentVideoCnt;
//    int m_CurrentImageCnt;
//    QMutex m_VideoLock;
//    QMutex m_ImageLock;
    QString m_Language;
    QString m_Standard;
    QMap<QString,QPixmap*> m_VideoPix;//文件对应的图片，用于排序
    PhotoEditor *m_phoneEditor;
    PlayerDialog* m_player;
};

#endif // MEDIAMANAGER_H
