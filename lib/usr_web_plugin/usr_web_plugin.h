#ifndef USR_WEB_PLUGIN_H
#define USR_WEB_PLUGIN_H

#include <QtGui/QWidget>
#include <ActiveQt/QAxBindable>

#include "ui_usr_web_plugin.h"
#include "FormViewWnd.h"
#include "FormLocalSetting.h"
#include "UsrDomain.h"

class usr_web_plugin : public QWidget, public QAxBindable
{
    Q_OBJECT
public:
    usr_web_plugin(QWidget *parent = 0);

private slots:
    void slotSelectViewWnd(short wndID);
    void slotDClickedViewWnd(short wndID);

    void slotOnBtnPlayPressed();
    void slotOnBtnPlayReleased();
    void slotOnBtnPlay();
    void slotOnBtnStopPressed();
    void slotOnBtnStopReleased();
    void slotOnBtnStop();
    void slotOnBtnSnapshotPressed();
    void slotOnBtnSnapshotReleased();
    void slotOnBtnSnapshot();
    void slotOnBtnLocalSettingPressed();
    void slotOnBtnLocalSettingReleased();
    void slotOnBtnLocalSetting();
    void slotOnBtnViewWnd1();
    void slotOnBtnViewWnd3();
    void slotOnBtnViewWnd4();
    void slotOnBtnStretch();

    public slots:
        void SetUnsAddr(QString unsIP, int unsPort);
        void SetLoginUser(QString name, QString pwd);
        void SetMediaSummaryInfo(QString robotID, int cameraNum);

signals:
        void signalSetUnsAddr(QString unsIP, int unsPort);
        void signalSetLoginUser(QString name, QString pwd);
        void signalSetMediaSummaryInfo(QString robotID, int cameraNum);

private:
    void loadImage();
    void initViewWnd();
    void showViewWnd(short displayLayout);
    void showViewWnd1();
    void showViewWnd3();
    void showViewWnd4();
    void showBtnIcon(short displayLayout);

    void resizeEvent(QResizeEvent* event);

private:
    Ui::usr_web_pluginClass ui;

    QIcon					m_iconPlay;
    QIcon					m_iconPlay_p;//press
    QIcon					m_iconStop;
    QIcon					m_iconStop_p;
    QIcon					m_iconSnapshot;
    QIcon					m_iconSnapshot_p;
    QIcon					m_iconLocalSetting;
    QIcon					m_iconLocalSetting_p;
    QIcon					m_iconViewWnd1Y;
    QIcon					m_iconViewWnd1N;
    QIcon					m_iconViewWnd3Y;
    QIcon					m_iconViewWnd3N;
    QIcon					m_iconViewWnd4Y;
    QIcon					m_iconViewWnd4N;
    QIcon					m_iconViewStretchY;
    QIcon					m_iconViewStretchN;

    FormLocalSetting*       m_formLocalSetting;

    short			        m_nSelectWnd;
    QVector<FormViewWnd*>	m_formViewWndVec;
    short					m_nLastDisplayLayout;
    short                   m_nDisplayLayout;

    bool                    m_bStretch;

    char                    m_szRobotID[ROBOT_ID_LEN];
    int                     m_nCameraNum;
    bool                    m_bPlayFlag;
};

#endif // USR_WEB_PLUGIN_H
