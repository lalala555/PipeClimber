#ifndef _CHANNEL_STORAGE_RETRIEVAL_H_
#define _CHANNEL_STORAGE_RETRIEVAL_H_

#include "UsrCommonConst.h"
#include "IMediaConsumer.h"
#include "ProxyThread.h"
#include "UnsCircleBuffer.h"

class ChannelStorageRetrieval
{
public:
    enum RetrievalDisplayMode
    {
        NextFrame			= 1,	//播放下一帧
        NextIFrame			= 2,	//播放下一个I帧
        PreviousIFrame		= 3     //播放上一个I帧
    };

public:
    ChannelStorageRetrieval(uint cacheBuffSize = CACHE_1M * 2);
    virtual ~ChannelStorageRetrieval(void);

    void SetChannelInfo(const char* robotID, ushort channelID);
    ushort GetChannelID();

    void SetConsumer(PIMediaConsumer consumer);
    PIMediaConsumer GetConsumer();
    virtual void StopConsume();
    virtual void ReleaseConsumer() = 0;
    void SetConsumeStatusCBFlag(bool cbFlag);
    void SetSkipBlankSpace(bool flag);

    int LocateTime(const INT64 locateTime, INT64& frameTimestamp);
    void SetPlaybackMode(int playbackMode);

    virtual int OpenSource(INT64 beginTime, INT64 endTime);
    virtual void CloseSource();
    virtual void PauseRetrieval();
    virtual void HandleBlankSpace() = 0;

    int Display(const int p_nPlayBackMode, const INT64 &p_nCurrPlayTime, INT64& p_nNextFrameTime);
    int GetFrameRate();

private:
    static int RunRetrievalFrame(ulong dwUser);
    virtual int RetrievalFrame() = 0;

    virtual int DoLocateTime(const INT64 locateTime, INT64& frameTimestamp)
    {
        return 0;
    }
    int CacheFrame();
    int playVideo(const int p_nPlayBackMode, const INT64 &p_nCurrPlayTime, INT64& p_nNextFrameTime);

protected:
    void ResetCacheBuff();

protected:
    char                m_sRobotID[ROBOT_ID_LEN];
    ushort              m_nChannelID;

    UnsCircleBuffer     m_CacheBuff;
    int                 m_nCacheErrCode;
    PProxyThread        m_ProxyThread;

    PIMediaConsumer     m_Consumer;
    bool                m_bConsumeStatusCBFlag;

    bool                m_bSkipBlankSpace;
    uint                m_nHandleBlankSpaceCount;   //处理空白区域的计数

    TsMediaFrame        m_Frame;
    TsMediaFrame*       m_pFrame;
    int					m_nPlaybackMode;		//记录当前的录像回放模式。包括播放下一帧，播放下一个I帧，播放上一个I帧
    INT64				m_nLastPlayTime;
    int					m_nFrameRate;

    bool                m_bTestConsumeFlag;
};
typedef ChannelStorageRetrieval* PChannelStorageRetrieval;

#endif //_CHANNEL_STORAGE_RETRIEVAL_H_