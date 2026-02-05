#include "SpiderMedia.h"
#include "RtspMediaSourceMgrV2.h"
#include "ClientConsumerMgr.h"
#include "USRError.h"
#include "UnsVersionTool.h"
#include "UnsVersion.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"

#include "WinAudioCapture.h"
#include "SdlAudioCapture.h"

USRPlayer* GetPlayerByID(int playerID);

#define TestSpider 0

#if TestSpider

#include "TcUnsThread.h"
#include "TcUnsTime.h"

//char c = BaseLogger::SetEnableConsole(1);

class SpiderTest : public TcUnsThread
{
public:
    SpiderTest()
        : TcUnsThread("SpiderTest")
    {
        Reset();
    }
    ~SpiderTest()
    {

    }

    void SetPlayerID(int playerID)
    {
        m_nPlayerID = playerID;
        m_nTestCnt = 0;
    }

    void StartModifyText()
    {
        m_bTestModifyText = true;
        TcUnsThread::Start();
    }
    void StopModifyText()
    {
        m_bTestModifyText = false;
    }
    void StartTestRecord(const char* file)
    {
        m_bTestRecord = true;
        strcpy(m_szRecordFile, file);
        char* pPos = strstr(m_szRecordFile, ".mp4");
        *pPos = '\0';

        USRPlayer* pPlayer = GetPlayerByID(m_nPlayerID);
        if (NULL == pPlayer)
            return;

        pPlayer->SetCBRecordStatus(CBRecordStatus, (ulong)this);
        TcUnsThread::Start();
    }
    void StopTestRecord()
    {
        m_bTestRecord = false;
    }

private:
    static void CALL_METHOD CBRecordStatus(int status, ulong dwUser)
    {
        SpiderTest* pObj = (SpiderTest*)dwUser;
        if (NULL == pObj)
            return;
        pObj->HandleRecordStatus(status);
    }
    void HandleRecordStatus(int status)
    {
        LOCK_UNSMUTEX(m_mutex);
        switch (status)
        {
        case USR_ERR_RECORD_BEGIN:
            m_nRecordCtrlStatus = Record_Started;
            break;
        case USR_ERR_RECORD_FAILED:
        case USR_ERR_RECORD_STOP:
            m_nRecordCtrlStatus = Recorc_Stopped;
            break;
        case USR_ERR_RECORD_AT_BLANK_SPACE:
            unsOutputDebug("No data..........\n");
            break;
        default:
            break;
        }
    }

private:
    void Reset()
    {
        m_bTestModifyText = false;
        m_bTestRecord = false;
        m_nTestCnt = 0;
        m_nRecordCtrlStatus = false;
        memset(m_szRecordFile, 0, 512);
        m_nRecordIndex = 0;
    }
    bool BeforeThreadStart()
    {
        TcUnsThread::SetRunInterval(100);
        return TcUnsThread::BeforeThreadStart();
    }
    bool AfterThreadStop()
    {
        while (m_nRecordCtrlStatus)
        {
            USRPlayer* pPlayer = GetPlayerByID(m_nPlayerID);
            if (NULL == pPlayer)
                break;

            pPlayer->StopRecord(false);
        }
        Reset();
        return TcUnsThread::AfterThreadStop();
    }
    int Thread()
    {
        if (!m_bTestModifyText && !m_bTestRecord)
            return -1;

        if (m_bTestModifyText)
        {
            /* if (m_nTestCnt % 10 == 0)
             {*/
            char szTime[64] = {0};
            INT64 nTime = TcUnsTime::GetMilliseconds();
            TcUnsTime::longTime2String(szTime, (uint)(nTime / 1000));
            uint nMsec = (uint)(nTime % 1000);

            char szText[128] = {0};
            sprintf(szText, "Test Modify Text %s.%u", szTime, nMsec);
            Spider_Media_ModifyFilterText(m_nPlayerID, Srod_Filter_BODY, 4, szText);
            //}
        }

        while (m_bTestRecord)
        {
            LOCK_UNSMUTEX(m_mutex);
            if (m_nTestCnt++ % 100 != 0)
                break;

            switch (m_nRecordCtrlStatus)
            {
            case Record_Started:
                {
                    USRPlayer* pPlayer = GetPlayerByID(m_nPlayerID);
                    if (NULL == pPlayer)
                        break;

                    LogFileDebug("record.log", "Spider TestRecord Stop, playerID:%d\n", m_nPlayerID);
                    pPlayer->StopRecord(false);
                    m_nRecordCtrlStatus = Record_Stopping;
                    break;
                }
            case Recorc_Stopped:
                {
                    char szFile[512] = { 0 };
                    sprintf(szFile, "%s_%u.mp4", m_szRecordFile, m_nRecordIndex++);

                    USRPlayer* pPlayer = GetPlayerByID(m_nPlayerID);
                    if (NULL == pPlayer)
                        break;

                    LogFileDebug("record.log", "Spider TestRecord Start, playerID:%d\n", m_nPlayerID);
                    int nRet = pPlayer->StartRecord(szFile);
                    if (USR_SUCCESS != nRet)
                        break;

                    m_nRecordCtrlStatus = Record_Starting;
                    break;
                }
            case Record_Starting: //这两种状态在回调中处理
            case Record_Stopping:
            default:
                break;
            }

            break;
        }
        if (!m_bTestRecord && m_nRecordCtrlStatus >= Record_Starting)
        {
            USRPlayer* pPlayer = GetPlayerByID(m_nPlayerID);
            if (NULL != pPlayer)
                pPlayer->StopRecord(false);

            m_nRecordCtrlStatus = false;
        }
        //m_nTestCnt++;
        return 0;
    }

private:
    int     m_nPlayerID;
    bool    m_bTestModifyText;
    bool    m_bTestRecord;

    enum RecordCtrlStatus
    {
        Recorc_Stopped = 0,
        Record_Stopping,
        Record_Starting,
        Record_Started

    };
    TcUnsMutex  m_mutex;
    uint    m_nTestCnt;
    char    m_nRecordCtrlStatus;
    char    m_szRecordFile[512];
    uint    m_nRecordIndex;
};

SpiderTest g_arrTest[2];
#endif // TestSpider

#ifdef _DEBUG
char c = BaseLogger::SetEnableConsole(true);
#else
char c = BaseLogger::SetEnableConsole(false);
#endif
int Spider_Media_Init(TsMediaChannelInfo channelInfo, ushort mediaSensitivitySecond)
{
    MediaInfo("%s cameraNum:%u\n", __FUNCTION__, channelInfo.nCameraNum);
    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    if (mediaSensitivitySecond > 0)
        pSourceMgr->SetMediaSensitivity(mediaSensitivitySecond);
    pSourceMgr->SetMediaChannelInfo(channelInfo);

    return USR_SUCCESS;
}
void Spider_Media_Uninit()
{
    MediaInfo("%s\n", __FUNCTION__);
    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    pSourceMgr->Stop();
}

void Spider_Media_SetCBMediaStatus(funcCBMediaStatusV2 cbFunc, ulong dwUser)
{
    MediaInfo("%s cbFunc:%p dwUser:%u\n", __FUNCTION__, cbFunc, dwUser);
    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    pSourceMgr->SetCallbackMediaStatus(cbFunc, dwUser);
}

void Spider_Media_Enable_Hardware_Acceleration(char enable)
{
    SDLRender::EnableHardwareAcceleration(enable);
}

int Spider_Media_Open_Player(ulong wndID)
{
    MediaInfo("%s wndID:%u\n", __FUNCTION__, wndID);
    RecodeVersion("./log/version.log", ENM_DVS_SDK, CLIENT_SDK_VERSION, __DATE__);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    return pConsumerMgr->InitPlayer(wndID);
}
void Spider_Media_Close_Player(int playID)
{
    MediaInfo("%s playID:%d\n", __FUNCTION__, playID);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    pConsumerMgr->UninitPlayer(playID);
}

USRPlayer* GetPlayerByID(int playerID)
{
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playerID);
    if (NULL == pConsumer)
        return NULL;

    return pConsumer->GetPlayer();
}

int Spider_Media_Snapshot(int playerID, const char* filename)
{
    MediaInfo("%s playID:%d %s\n", __FUNCTION__, playerID, filename);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->LocalSnapshot(filename);
}

int Spider_Media_Remote_Snapshot(int channelID, const char* filename)
{
    MediaInfo("%s %d channel:%d\n", __FUNCTION__, channelID);
    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    int nRet = pSourceMgr->Snapshot(channelID, filename);
    return nRet;
}

int Spider_Media_SetFilterText(int playerID, SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt)
{
    MediaInfo("%s playID:%d Type:%d\n", __FUNCTION__, playerID, filterType);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if (NULL == pPlayer)
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->SetFilterText(filterType, font, parrText, size, showFrameCnt);
}
int Spider_Media_ModifyFilterText(int playerID, SrodFilterType filterType, int textIndex, char* newText)
{
    //爬行器频繁修改正文，屏蔽日志
    if (Srod_Filter_BODY != filterType)
        MediaInfo("%s playID:%d type:%d index:%d\n", __FUNCTION__, playerID, filterType, textIndex);

    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if (NULL == pPlayer)
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->ModifyFilterText(filterType, textIndex, newText);
}
int Spider_Media_DisableFilterText(int playerID, SrodFilterType filterType, char disable)
{
    MediaInfo("%s playID:%d type:%d disable:%d\n", __FUNCTION__, playerID, filterType, disable);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if (NULL == pPlayer)
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->DisableFilterText(filterType, disable);
}

int Spider_Media_SetCBRecordStatus(int playerID, funcCBRecordStatus cbFunc, ulong dwUser)
{
    MediaInfo("%s playID:%d %p\n", __FUNCTION__, playerID, cbFunc);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if (NULL == pPlayer)
        return USR_ERR_SYS_NOT_FOUND;

    pPlayer->SetCBRecordStatus(cbFunc, dwUser);
    return USR_SUCCESS;
}

int Spider_Media_StartRecord(int playerID, const char* file)
{
#if TestSpider
    g_arrTest[playerID - 1].StartTestRecord(file);
    return USR_SUCCESS;
#endif // TestSpider

    MediaInfo("%s playID:%d %s\n", __FUNCTION__, playerID, file);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->StartRecord(file);
}

int Spider_Media_PauseRecord(int playerID, char pause)
{
    MediaInfo("%s playID:%d\n", __FUNCTION__, playerID);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->PauseRecord(pause);
}

int Spider_Media_StopRecord(int playerID, int forceStop)
{
#if TestSpider
    g_arrTest[playerID - 1].StopTestRecord();
    return USR_SUCCESS;
#endif // TestSpider

    MediaInfo("%s playID:%d forceStop:%d\n", __FUNCTION__, playerID, forceStop);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return USR_ERR_SYS_NOT_FOUND;

    return pPlayer->StopRecord(forceStop);
}

void Spider_Media_SetCBStreamYUV(int playID, funcCBStreamYUV func, ulong dwUser)
{
    MediaInfo("%s playID:%d\n", __FUNCTION__, playID);
    USRPlayer* pPlayer = GetPlayerByID(playID);
    if ( NULL == pPlayer )
        return ;

    pPlayer->SetCBStreamYUV(func, dwUser);
}

void Spider_Media_SetCBPlayStatus(int playID, funcCBPlayStatus cbFun, ulong dwUser)
{
    MediaInfo("%s playID:%d\n", __FUNCTION__, playID);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return;

    pConsumer->SetCBPlayStatus(cbFun, dwUser);
}

void Spider_Media_Stretch(int playerID, char stretch)
{
    MediaInfo("%s playID:%d stretch:%d\n", __FUNCTION__, playerID, stretch);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return ;

    pPlayer->SetStretch((bool)stretch);
}
void Spider_Media_ResizeWindow(int playerID, int width, int height)
{
    MediaInfo("%s playID:%d width:%d height:%d\n", __FUNCTION__, playerID, width, height);
    USRPlayer* pPlayer = GetPlayerByID(playerID);
    if ( NULL == pPlayer )
        return ;

    pPlayer->ResizeWindow(width, height);
}

int Spider_Media_Open(int channelID, int streamID, int playID)
{
    MediaInfo("%s %d/%d playID:%d\n", __FUNCTION__, channelID, streamID, playID);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PIMediaConsumer pConsumer = pConsumerMgr->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    TsMediaSourceID sourceID;
    UNS_ZERO(sourceID);
    sourceID.nChannelID = channelID;
    sourceID.nStreamID = streamID;

#if TestSpider
    g_arrTest[playID - 1].SetPlayerID(playID);
    g_arrTest[playID - 1].StartModifyText();
#endif

    pConsumer->SetMediaSourceID(sourceID);
    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    int nRet = pSourceMgr->InitMedia(sourceID, pConsumer);
    MediaInfo("%s %d %d/%d playID:%d\n", __FUNCTION__, __LINE__, channelID, streamID, playID);
    return nRet;
}

int Spider_Media_Close(int channelID, int streamID, int playID)
{
    MediaInfo("%s %d/%d playID:%d\n", __FUNCTION__, channelID, streamID, playID);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = pConsumerMgr->GetMediaConsumer(playID);
    if (NULL == pConsumer)
    {
        MediaInfo("%s %d %d/%d playID:%d\n", __FUNCTION__, __LINE__, channelID, streamID, playID);
        return USR_ERR_SYS_NULL_POINTER;
    }

    TsMediaSourceID sourceID;
    UNS_ZERO(sourceID);
    sourceID.nChannelID = channelID;
    sourceID.nStreamID = streamID;

#if TestSpider
    g_arrTest[playID - 1].Stop();
#endif

    RtspMediaSourceMgrV2* pSourceMgr = RtspMediaSourceMgrV2::GetInstance();
    pSourceMgr->UninitMedia(sourceID, pConsumer->GetConsumerID());

    pConsumer->ClosePlayer();

    MediaInfo("%s %d %d/%d playID:%d\n", __FUNCTION__, __LINE__, channelID, streamID, playID);
    return USR_SUCCESS;
}
int Spider_Media_AudioOn(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    return pConsumer->AudioOn();
}
int Spider_Media_AudioOff(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    return pConsumer->AudioOff();
}
int Spider_Media_StartTalkback(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
#if USE_SDL_AUDIO_CAPTURE
    SdlAudioCapture* pAudioCapture = SdlAudioCapture::GetInstance();
#else
    WinAudioCapture* pAudioCapture = WinAudioCapture::GetInstance();
#endif
    int nRet = pAudioCapture->Open();
    if (USR_SUCCESS != nRet)
        return nRet;

    do
    {
        nRet = USR_ERR_SYS_NOT_FOUND;
        PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
        if (NULL == pConsumer)
            break;

        nRet = pConsumer->StartTalkback();
    } while (0);

    if (USR_SUCCESS != nRet)
    {
        //pSourceMgr->StopTalkback(channelID, streamID);
        pAudioCapture->Close();
        return nRet;
    }

    return USR_SUCCESS;
}
int Spider_Media_StopTalkback(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
#if USE_SDL_AUDIO_CAPTURE
    SdlAudioCapture* pAudioCapture = SdlAudioCapture::GetInstance();
#else
    WinAudioCapture* pAudioCapture = WinAudioCapture::GetInstance();
#endif
    pAudioCapture->Close();

//     ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
//     nRet = pSourceMgr->StopTalkback(channelID, streamID);

    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_SUCCESS;

    int nRet = pConsumer->StopTalkback();
    //MediaInfo("%s:%d %d %d ret:%d\n", __FUNCTION__, channelID, streamID, playID, nRet);
    return USR_SUCCESS;
}