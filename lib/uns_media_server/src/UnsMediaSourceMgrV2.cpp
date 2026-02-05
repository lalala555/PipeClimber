#include "UnsMediaSourceMgrV2.h"
#include "USRError.h"

UnsMediaSourceMgrV2::UnsMediaSourceMgrV2(void)
{
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        m_arrMediaSource[i].SetMediaSensitivity(10);   //默认10秒无数据断流
        m_arrMediaSource[i].SetStreamKeeping(true);    //默认保持流
		m_arrMediaSource[i].SetMediaSourceMgr(this);
    }
}

UnsMediaSourceMgrV2::~UnsMediaSourceMgrV2(void)
{
    PRtspRobotMediaSourceVec::iterator iter = m_rtspMediaSourceVec.begin();
    while ( iter != m_rtspMediaSourceVec.end() )
    {
        PRtspRobotMediaSource pRtspMediaSource = *iter;
        pRtspMediaSource->StopMedia();
        m_rtspMediaSourceVec.erase(iter++);
        delete pRtspMediaSource;
    }

    iter = m_idleRtspMediaSourceVec.begin();
    while ( iter != m_idleRtspMediaSourceVec.end() )
    {
        PRtspRobotMediaSource pRtspMediaSource = *iter;
        m_idleRtspMediaSourceVec.erase(iter++);
        delete pRtspMediaSource;
    }
}

void UnsMediaSourceMgrV2::SetMediaSensitivity(ushort sencond)
{
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
        m_arrMediaSource[i].SetMediaSensitivity(sencond);
}
void UnsMediaSourceMgrV2::SetStreamKeeping(bool keepingFlag)
{
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
        m_arrMediaSource[i].SetStreamKeeping(keepingFlag);
}

void UnsMediaSourceMgrV2::EnableRtmp()
{
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
        m_arrMediaSource[i].EnableRtmp();
}

int UnsMediaSourceMgrV2::RobotOnline(const TsRobotInfo& robotInfo)
{
    LOCK_UNSMUTEX(m_mutex);
    PRtspRobotMediaSourceVec::iterator iter = m_rtspMediaSourceVec.begin();
    for ( ; iter != m_rtspMediaSourceVec.end(); ++iter)
    {
        PRtspRobotMediaSource pRtspMediaSource = *iter;
        if (0 != strcmp(robotInfo.sRobotID, pRtspMediaSource->GetRobotID()))
            continue;

        //如果服务器启动代理rtsp，则这里不更新机器人在线状态
        return USR_SUCCESS;
    }

    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        const char* robotID = m_arrMediaSource[i].GetRobotID();
        if (0 != strlen(robotID))
            continue;

        m_arrMediaSource[i].RobotOnline(robotInfo);
        return USR_SUCCESS;
    }
    return USR_ERR_SYS_QUEUE_FULL;
}

int UnsMediaSourceMgrV2::StartMediaSource(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& mediaSocket)
{
    LOCK_UNSMUTEX(m_mutex);
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        if (0 != strcmp(mediaSourceID.sRobotID, m_arrMediaSource[i].GetRobotID()))
            continue;

        m_arrMediaSource[i].StartMediaSource(mediaSourceID, mediaSocket);
        //同步消息
      //  UpdateMediaStatus(mediaSourceID.sRobotID);
        PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(mediaSourceID.sRobotID);
        if (m_MediaSourceMap.end() == iter)
        {
            PIRobotMediaSource pSource = &m_arrMediaSource[i];
            m_MediaSourceMap.insert(std::make_pair(mediaSourceID.sRobotID, pSource));
        }
        TcUnsThread::Start();
        return USR_SUCCESS;
    }
    return USR_ERR_SYS_NOT_READY;
}

int UnsMediaSourceMgrV2::StartMediaSource(const TsMediaChannelInfo& channelInfo)
{
    LOCK_UNSMUTEX(m_mutex);
    PRtspRobotMediaSource pRtspMediaSource = NULL;
    PRtspRobotMediaSourceVec::iterator iter = m_idleRtspMediaSourceVec.begin();
    if (iter != m_idleRtspMediaSourceVec.end())
    {
        pRtspMediaSource = *iter;
        m_idleRtspMediaSourceVec.erase(iter);
    }
    else
        pRtspMediaSource = new RtspRobotMediaSource();

    pRtspMediaSource->SetMediaChannelInfo(channelInfo);

    m_rtspMediaSourceVec.push_back(pRtspMediaSource);
    return USR_SUCCESS;
}

int UnsMediaSourceMgrV2::StopMediaSource(const char* robotID)
{
    LOCK_UNSMUTEX(m_mutex);
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        if (0 != strcmp(robotID, m_arrMediaSource[i].GetRobotID()))
            continue;

        m_arrMediaSource[i].StopMedia();
        //同步消息
      //  UpdateMediaStatus(robotID);
        DeleteRobot(robotID);
        return USR_SUCCESS;
    }

    PRtspRobotMediaSourceVec::iterator iter = m_rtspMediaSourceVec.begin();
    for ( ; iter != m_rtspMediaSourceVec.end(); ++iter)
    {
        PRtspRobotMediaSource pRtspMediaSource = *iter;
        if (0 != strcmp(robotID, pRtspMediaSource->GetRobotID()))
            continue;

        pRtspMediaSource->StopMedia();
        DeleteRobot(robotID);
        m_rtspMediaSourceVec.erase(iter);
        m_idleRtspMediaSourceVec.push_back(pRtspMediaSource);
        break;
    }
    return USR_SUCCESS;
}

int UnsMediaSourceMgrV2::StopMediaSource(const TsMediaSourceID& mediaSourceID)
{
    LOCK_UNSMUTEX(m_mutex);
    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        if (0 != strcmp(mediaSourceID.sRobotID, m_arrMediaSource[i].GetRobotID()))
            continue;

        m_arrMediaSource[i].StopMedia(mediaSourceID.nChannelID);
        //同步消息
     //   UpdateMediaStatus(mediaSourceID.sRobotID);
        break;
    }

    return USR_SUCCESS;
}

PIRobotMediaSource UnsMediaSourceMgrV2::GetMediaSource(const char* robotID)
{
    if (NULL == robotID)
        return NULL;

    for (int i = 0; i < MAX_ROBOT_NUM; ++i)
    {
        if (0 != strcmp(robotID, m_arrMediaSource[i].GetRobotID()))
            continue;

        return &m_arrMediaSource[i];
    }

    PRtspRobotMediaSourceVec::iterator iter = m_rtspMediaSourceVec.begin();
    for ( ; iter != m_rtspMediaSourceVec.end(); ++iter)
    {
        PRtspRobotMediaSource pRtspMediaSource = *iter;
        if (0 != strcmp(robotID, pRtspMediaSource->GetRobotID()))
            continue;

        return pRtspMediaSource;
    }
    return NULL;
}
