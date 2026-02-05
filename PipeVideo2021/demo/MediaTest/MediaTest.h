#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_MediaTest.h"
#include "SrodPipeVideoDefine.pb.h"

class MediaTest : public QMainWindow
{
    Q_OBJECT

public:
    MediaTest(QWidget* parent = Q_NULLPTR);
    virtual ~MediaTest();

public slots:
    void on_btnPlay_clicked();
    void on_btnStop_clicked();
    void on_btnSnapshot_clicked();
    void on_ckbModifyOSD_stateChanged(int state);
    void on_timerModify();
    void on_btnStartRecord_clicked();
    void on_btnPause_clicked();
    void on_btnStopRecord_clicked();
    void on_RecordStatus(int status, int error, long long timestamp);

signals:
    void sig_RecordStatus(int status, int error, long long timestamp);
private:
    void enableBtn();
    void createOSD();
    virtual void resizeEvent(QResizeEvent* event);

    static void __stdcall cbRecordStatus(int status, int error, long long timestamp, void* dwUser);

private:
    enum MediaStatus
    {
        Media_Stop,
        Media_Running
    };

    Ui::MediaTestClass ui;
    long long		                 m_playerHandle;
    long long		                 m_mediaHandle;
    long long		                 m_playerHandle_2;
    long long		                 m_mediaHandle_2;
    MediaStatus                      m_mediaStatus;
    Srod::PipeVideo::RECORD_STATE    m_recordStatus;
    QTimer*                          m_timer;
    int                              m_nModifyCnt;
    int                              m_nRecDropCnt;
};
