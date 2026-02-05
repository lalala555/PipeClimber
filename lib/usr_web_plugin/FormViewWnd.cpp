#include "FormViewWnd.h"
#include <QDateTime>
#include "UnsMediaSdk.h"
#include "USRError.h"
#include <QDebug>
#include <QMessageBox>
#include <atlconv.h>
#include "UsrWebPluginCommon.h"
#include "PluginLocalSetting.h"

FormViewWnd::FormViewWnd(short wndID, QWidget *parent)
    : QFrame(parent)
    ,m_nWndID(wndID)
{
    ui.setupUi(this);
    setStyleSheet ("QFrame{border: 1px solid rgb(200,200,200);}");

    m_nPlayerID = SLD_Player_Init((ulong)ui.widget->winId());
}

FormViewWnd::~FormViewWnd()
{
    SLD_Player_Uninit(m_nPlayerID);
}

void FormViewWnd::mouseReleaseEvent(QMouseEvent* event)
{
    emit signalSelect(m_nWndID);
}

void FormViewWnd::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (Qt::LeftButton != event->button())
        return;

    emit signalDClicked(m_nWndID);
}

void FormViewWnd::resizeEvent(QResizeEvent* event)
{
    //qDebug()<<__FUNCTION__<<__LINE__;
    SLD_Player_ResizeWindow(m_nPlayerID, event->size().width(), event->size().height());
}

void FormViewWnd::selectWnd(bool selectFlag)
{
    if (selectFlag)
        setStyleSheet ("QFrame{border: 1px solid rgb(255,0,0);}");
    else
        setStyleSheet ("QFrame{border: 1px solid rgb(200,200,200);}");
    update();
}

int FormViewWnd::getPlayerID()
{
    return m_nPlayerID;
}

short FormViewWnd::getWndID()
{
    return m_nWndID;
}
void FormViewWnd::StretchPlay(bool stretchFlag)
{
    SLD_Player_SetStretch(m_nPlayerID, stretchFlag);
}

void FormViewWnd::Snapshot(const char* snapshotType, char* robotID, short channelID)
{
    if (0 == m_nPlayerID)
        return ;

    QDateTime dateTime = QDateTime::currentDateTime();
    char szFileName[255] = {0};
    sprintf(szFileName, "%s\\%s_%d_%04d%02d%02d-%02d%02d%02d.%s", PluginLocalSetting::getInstance()->getSnapshotPath(),
        robotID, channelID, dateTime.date().year(), dateTime.date().month(), dateTime.date().day(),
        dateTime.time().hour(), dateTime.time().minute(), dateTime.time().second(), snapshotType);
    int nRet = SLD_Player_Snapshot(m_nPlayerID, szFileName);

    QString qstrInfo;
    if (USR_SUCCESS != nRet)
    {
        qstrInfo.sprintf("snapshot %s failed:%d", szFileName, nRet);
        QMessageBox::information(NULL, "snapshot", qstrInfo);
        return;
    }
    if (PluginLocalSetting::getInstance()->getSnapshotOpenFlag())
    {
        USES_CONVERSION;
        ShellExecute(nullptr, A2CW("open"), A2CW(szFileName), A2CW(""), A2CW(""), SW_SHOW);
    }
}