#include "usr_web_plugin.h"

#include <ActiveQt/QAxFactory>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include "UnsMediaSdk.h"
#include <QDebug>
#include "UsrWebPluginCommon.h"


usr_web_plugin::usr_web_plugin(QWidget *parent)
    : QWidget(parent)
//     ,m_iconViewWnd1Y("./video1_on.png")
//     ,m_iconViewWnd1N("./video1.png")
//     ,m_iconViewWnd3Y("./video3_on.png")
//     ,m_iconViewWnd3N("./video3.png")
//     ,m_iconViewWnd4Y("./video4_on.png")
//     ,m_iconViewWnd4N("./video4.png")
    //,m_iconSnapshot("./image/snapshot.ico")
{
    ui.setupUi(this);

    m_nSelectWnd = 0;
    m_nLastDisplayLayout = 4;
    m_nDisplayLayout = 4;
    m_bStretch = false;
    m_bPlayFlag = false;

    memset(m_szRobotID, 0, ROBOT_ID_LEN);
    m_nCameraNum = 0;

    m_formLocalSetting = NULL;

    loadImage();

    connect(this, SIGNAL(signalSetUnsAddr(QString, int)), this, SLOT(SetUnsAddr(QString, int)));
    connect(this, SIGNAL(signalSetLoginUser(QString, QString)), this, SLOT(SetLoginUser(QString, QString)));
    connect(this, SIGNAL(signalSetMediaSummaryInfo(QString, int)), this, SLOT(SetMediaSummaryInfo(QString, int)));

    connect(ui.btnPlay, SIGNAL(pressed()), this, SLOT(slotOnBtnPlayPressed()));
    connect(ui.btnPlay, SIGNAL(released()), this, SLOT(slotOnBtnPlayReleased()));
    connect(ui.btnPlay, SIGNAL(clicked()), this, SLOT(slotOnBtnPlay()));

    connect(ui.btnStop, SIGNAL(pressed()), this, SLOT(slotOnBtnStopPressed()));
    connect(ui.btnStop, SIGNAL(released()), this, SLOT(slotOnBtnStopReleased()));
    connect(ui.btnStop, SIGNAL(clicked()), this, SLOT(slotOnBtnStop()));

    connect(ui.btnSnapshot, SIGNAL(pressed()), this, SLOT(slotOnBtnSnapshotPressed()));
    connect(ui.btnSnapshot, SIGNAL(released()), this, SLOT(slotOnBtnSnapshotReleased()));
    connect(ui.btnSnapshot, SIGNAL(clicked()), this, SLOT(slotOnBtnSnapshot()));

    connect(ui.btnLocalSetting, SIGNAL(pressed()), this, SLOT(slotOnBtnLocalSettingPressed()));
    connect(ui.btnLocalSetting, SIGNAL(released()), this, SLOT(slotOnBtnLocalSettingReleased()));
    connect(ui.btnLocalSetting, SIGNAL(clicked()), this, SLOT(slotOnBtnLocalSetting()));

    connect(ui.btnLayout1Wnd, SIGNAL(clicked()), this, SLOT(slotOnBtnViewWnd1()));
    connect(ui.btnLayout3Wnd, SIGNAL(clicked()), this, SLOT(slotOnBtnViewWnd3()));
    connect(ui.btnLayout4Wnd, SIGNAL(clicked()), this, SLOT(slotOnBtnViewWnd4()));
    connect(ui.btnStretch, SIGNAL(clicked()), this, SLOT(slotOnBtnStretch()));

    initViewWnd();

    ui.btnPlay->setIcon(m_iconPlay);
    ui.btnPlay->setIconSize(ui.btnPlay->size());

    ui.btnStop->setIcon(m_iconStop);
    ui.btnStop->setIconSize(ui.btnStop->size());

    ui.btnSnapshot->setIcon(m_iconSnapshot);
    ui.btnSnapshot->setIconSize(ui.btnSnapshot->size());

    ui.btnLocalSetting->setIcon(m_iconLocalSetting);
    ui.btnLocalSetting->setIconSize(ui.btnLocalSetting->size());

    slotOnBtnStretch();

    //setStyleSheet("QWidget{background:rgb(4, 48, 139)}");
}

void usr_web_plugin::loadImage()
{
    char szInfo[512] = {0};
    char* szPath = GetSelfModuleHandlePath();

    sprintf(szInfo, "%s\\play.png", szPath);
    m_iconPlay.addFile(szInfo);
    sprintf(szInfo, "%s\\play_p.png", szPath);
    m_iconPlay_p.addFile(szInfo);
    sprintf(szInfo, "%s\\stop.png", szPath);
    m_iconStop.addFile(szInfo);
    sprintf(szInfo, "%s\\stop_p.png", szPath);
    m_iconStop_p.addFile(szInfo);
    sprintf(szInfo, "%s\\snap.png", szPath);
    m_iconSnapshot.addFile(szInfo);
    sprintf(szInfo, "%s\\snap_p.png", szPath);
    m_iconSnapshot_p.addFile(szInfo);
    sprintf(szInfo, "%s\\setting.png", szPath);
    m_iconLocalSetting.addFile(szInfo);
    sprintf(szInfo, "%s\\setting_p.png", szPath);
    m_iconLocalSetting_p.addFile(szInfo);

    sprintf(szInfo, "%s\\video1_on.png", szPath);
    m_iconViewWnd1Y.addFile(szInfo);
    sprintf(szInfo, "%s\\video1.png", szPath);
    m_iconViewWnd1N.addFile(szInfo);
    sprintf(szInfo, "%s\\video3_on.png", szPath);
    m_iconViewWnd3Y.addFile(szInfo);
    sprintf(szInfo, "%s\\video3.png", szPath);
    m_iconViewWnd3N.addFile(szInfo);
    sprintf(szInfo, "%s\\video4_on.png", szPath);
    m_iconViewWnd4Y.addFile(szInfo);
    sprintf(szInfo, "%s\\video4.png", szPath);
    m_iconViewWnd4N.addFile(szInfo);

    sprintf(szInfo, "%s\\viedo_stretch.png", szPath);
    m_iconViewStretchY.addFile(szInfo);
    sprintf(szInfo, "%s\\video_stretch_no.png", szPath);
    m_iconViewStretchN.addFile(szInfo);
}

QAXFACTORY_DEFAULT(usr_web_plugin,
    "{AE267A3F-3089-4846-BAA1-1627919B6E32}",
    "{EAEB365C-5FBA-4E67-A314-D0BFBC25D918}",
    "{C5758C44-AA96-461F-97EC-1B44FADA6982}",
    "{E947868E-0E24-4E9E-8A69-58EA16C700DF}",
    "{E04A7C32-BBCE-44B2-8D0E-967FD4C8F642}")

void usr_web_plugin::initViewWnd()
{
    for (int i = 0; i < 4; ++i)
    {
        FormViewWnd* pViewWnd = new FormViewWnd(i + 1, this);
        m_formViewWndVec.append(pViewWnd);
        connect(pViewWnd, SIGNAL(signalSelect(short)), this, SLOT(slotSelectViewWnd(short)));
        connect(pViewWnd, SIGNAL(signalDClicked(short)), this, SLOT(slotDClickedViewWnd(short)));
        pViewWnd->hide();
    }
}

void usr_web_plugin::resizeEvent(QResizeEvent* event)
{
    showViewWnd(m_nDisplayLayout);
    showBtnIcon(m_nDisplayLayout);
}

void usr_web_plugin::showViewWnd(short displayLayout)
{
    for (int i = 0; i < m_formViewWndVec.size(); ++i)
    {
        ui.gridLayout->removeWidget(m_formViewWndVec.at(i));
    }
    if (1 == displayLayout)
    {
        showViewWnd1();
    }
    else if (3 == displayLayout)
    {
        showViewWnd3();
    }
    else if (4 == displayLayout)
    {
        showViewWnd4();
    }
    showBtnIcon(displayLayout);
}

void usr_web_plugin::showViewWnd1()
{
    unsigned short nSelWnd = m_nSelectWnd > 0 ? m_nSelectWnd : 1;
    for (int i = 0; i < m_formViewWndVec.size(); ++i)
    {
        if (i != nSelWnd -1)
            m_formViewWndVec.at(i)->hide();
        else
            m_formViewWndVec.at(i)->show();
    }
    ui.gridLayout->addWidget(m_formViewWndVec.at(nSelWnd-1), 0, 0, 1, 1);
    ui.gridLayout->setColumnStretch(0, 1);
    ui.gridLayout->setColumnStretch(1, 0);
}
void usr_web_plugin::showViewWnd3()
{
    m_formViewWndVec.at(3)->hide();
    m_formViewWndVec.at(0)->show();
    m_formViewWndVec.at(1)->show();
    m_formViewWndVec.at(2)->show();
    ui.gridLayout->addWidget(m_formViewWndVec.at(0), 0, 0, 2, 1);
    ui.gridLayout->addWidget(m_formViewWndVec.at(1), 0, 1, 1, 1);
    ui.gridLayout->addWidget(m_formViewWndVec.at(2), 1, 1, 1, 1);
    ui.gridLayout->setColumnStretch(0, 2);
    ui.gridLayout->setColumnStretch(1, 1);
}
void usr_web_plugin::showViewWnd4()
{
    m_formViewWndVec.at(0)->show();
    m_formViewWndVec.at(1)->show();
    m_formViewWndVec.at(2)->show();
    m_formViewWndVec.at(3)->show();
    ui.gridLayout->addWidget(m_formViewWndVec.at(0), 0, 0, 1, 1);
    ui.gridLayout->addWidget(m_formViewWndVec.at(1), 0, 1, 1, 1);
    ui.gridLayout->addWidget(m_formViewWndVec.at(2), 1, 1, 1, 1);
    ui.gridLayout->addWidget(m_formViewWndVec.at(3), 1, 0, 1, 1);
    ui.gridLayout->setColumnStretch(0, 1);
    ui.gridLayout->setColumnStretch(1, 1);
}

void usr_web_plugin::showBtnIcon(short displayLayout)
{
    if (1 == displayLayout)
    {
        ui.btnLayout1Wnd->setIcon(m_iconViewWnd1Y);
        ui.btnLayout3Wnd->setIcon(m_iconViewWnd3N);
        ui.btnLayout4Wnd->setIcon(m_iconViewWnd4N);
    }
    else if (3 == displayLayout)
    {
        ui.btnLayout1Wnd->setIcon(m_iconViewWnd1N);
        ui.btnLayout3Wnd->setIcon(m_iconViewWnd3Y);
        ui.btnLayout4Wnd->setIcon(m_iconViewWnd4N);
    }
    else if (4 == displayLayout)
    {
        ui.btnLayout1Wnd->setIcon(m_iconViewWnd1N);
        ui.btnLayout3Wnd->setIcon(m_iconViewWnd3N);
        ui.btnLayout4Wnd->setIcon(m_iconViewWnd4Y);
    }

    ui.btnLayout1Wnd->setIconSize(ui.btnLayout1Wnd->size());
    ui.btnLayout3Wnd->setIconSize(ui.btnLayout3Wnd->size());
    ui.btnLayout4Wnd->setIconSize(ui.btnLayout4Wnd->size());
}


void usr_web_plugin::slotSelectViewWnd(short wndID)
{
    if (wndID > m_formViewWndVec.size())
        return;

    if (wndID == m_nSelectWnd)
        return;

    if (m_nSelectWnd > 0)
        m_formViewWndVec[m_nSelectWnd -1]->selectWnd(false);

    m_nSelectWnd = wndID;
    m_formViewWndVec[m_nSelectWnd -1]->selectWnd(true);
}

void usr_web_plugin::slotDClickedViewWnd(short wndID)
{
    if (wndID > m_formViewWndVec.size())
        return;

    if (1 == m_nDisplayLayout)
        m_nDisplayLayout = m_nLastDisplayLayout;
    else
        m_nDisplayLayout = 1;

    showViewWnd(m_nDisplayLayout);
    showBtnIcon(m_nDisplayLayout);
}

void usr_web_plugin::SetUnsAddr(QString unsIP, int unsPort)
{
    SLD_LiveMedia_SetUnsAddr(unsIP.toAscii().data(), unsPort);
}

void usr_web_plugin::SetLoginUser(QString name, QString pwd)
{
    SLD_LiveMedia_SetLoginUser(name.toAscii().data(), pwd.toAscii().data());
}
void usr_web_plugin::SetMediaSummaryInfo(QString robotID, int cameraNum)
{
    char szRobotID[ROBOT_ID_LEN] = {0};
    strcpy(szRobotID, robotID.toAscii().data());
    if (0 != strcmp(m_szRobotID, szRobotID) || cameraNum != m_nCameraNum)
    {
        slotOnBtnStop();
        strcpy(m_szRobotID, szRobotID);
        m_nCameraNum = cameraNum;
    }

    int nRet = SLD_LiveMedia_SetRobotInfo(m_szRobotID, m_nCameraNum);

    slotOnBtnPlay();
}

void usr_web_plugin::slotOnBtnPlayPressed()
{
    ui.btnPlay->setIcon(m_iconPlay_p);
    ui.btnPlay->setIconSize(ui.btnPlay->size());
}

void usr_web_plugin::slotOnBtnPlayReleased()
{
    ui.btnPlay->setIcon(m_iconPlay);
    ui.btnPlay->setIconSize(ui.btnPlay->size());
}

void usr_web_plugin::slotOnBtnStopPressed()
{
    ui.btnStop->setIcon(m_iconStop_p);
    ui.btnStop->setIconSize(ui.btnStop->size());
}

void usr_web_plugin::slotOnBtnStopReleased()
{
    ui.btnStop->setIcon(m_iconStop);
    ui.btnStop->setIconSize(ui.btnStop->size());
}

void usr_web_plugin::slotOnBtnSnapshotPressed()
{
    ui.btnSnapshot->setIcon(m_iconSnapshot_p);
    ui.btnSnapshot->setIconSize(ui.btnSnapshot->size());
}

void usr_web_plugin::slotOnBtnSnapshotReleased()
{
    ui.btnSnapshot->setIcon(m_iconSnapshot);
    ui.btnSnapshot->setIconSize(ui.btnSnapshot->size());
}

void usr_web_plugin::slotOnBtnLocalSettingPressed()
{
    ui.btnLocalSetting->setIcon(m_iconLocalSetting_p);
    ui.btnLocalSetting->setIconSize(ui.btnLocalSetting->size());
}

void usr_web_plugin::slotOnBtnLocalSettingReleased()
{
    ui.btnLocalSetting->setIcon(m_iconLocalSetting);
    ui.btnLocalSetting->setIconSize(ui.btnLocalSetting->size());
}

void usr_web_plugin::slotOnBtnPlay()
{
    PluginOutputDebug(__FUNCTION__);
    if (m_bPlayFlag)
        return ;

    int nRet = -1;
    for (int i = 0; i < m_nCameraNum; ++i)
    {
        nRet = SLD_LiveMedia_OpenStream(i +1, 0, m_formViewWndVec.at(i)->getPlayerID());
    }
    m_bPlayFlag = true;
}

void usr_web_plugin::slotOnBtnStop()
{
    if (!m_bPlayFlag)
        return ;
    for (int i = 0; i < m_nCameraNum; ++i)
    {
        SLD_LiveMedia_CloseStream(i +1, 0, m_formViewWndVec.at(i)->getPlayerID());
    }
    SLD_LiveMedia_StopMediaSource();
    m_bPlayFlag = false;
}
void usr_web_plugin::slotOnBtnViewWnd1()
{
    m_nDisplayLayout = 1;
    //m_nLastDisplayLayout = m_nDisplayLayout;
    showViewWnd(m_nDisplayLayout);
    showBtnIcon(m_nDisplayLayout);
}
void usr_web_plugin::slotOnBtnViewWnd3()
{
    m_nDisplayLayout = 3;
    m_nLastDisplayLayout = m_nDisplayLayout;
    showViewWnd(m_nDisplayLayout);
    showBtnIcon(m_nDisplayLayout);
}
void usr_web_plugin::slotOnBtnViewWnd4()
{
    m_nDisplayLayout = 4;
    m_nLastDisplayLayout = m_nDisplayLayout;
    showViewWnd(m_nDisplayLayout);
    showBtnIcon(m_nDisplayLayout);
}

void usr_web_plugin::slotOnBtnSnapshot()
{
    if (0 != m_nSelectWnd)
    {
        m_formViewWndVec[m_nSelectWnd -1]->Snapshot("jpg", m_szRobotID, m_nSelectWnd);
        return ;
    }
    for (int i = 0; i < m_formViewWndVec.size(); ++i)
    {
        m_formViewWndVec[i]->Snapshot("jpg", m_szRobotID, i+1);
    }
}

void usr_web_plugin::slotOnBtnLocalSetting()
{
    PluginOutputDebug(__FUNCTION__);
    if (NULL == m_formLocalSetting)
    {
        m_formLocalSetting = new FormLocalSetting(this);
        //m_formLocalSetting->setMod
    }
    m_formLocalSetting->show();
}

void usr_web_plugin::slotOnBtnStretch()
{
    m_bStretch = !m_bStretch;

    for (int i = 0; i < m_formViewWndVec.size(); ++i)
    {
        m_formViewWndVec.at(i)->StretchPlay(m_bStretch);
    }
    if (m_bStretch)
        ui.btnStretch->setIcon(m_iconViewStretchN);
    else
        ui.btnStretch->setIcon(m_iconViewStretchY);

    ui.btnStretch->setIconSize(ui.btnStretch->size());
}

