#ifndef _ROBOT_STORAGE_RETRIEVAL_H_
#define _ROBOT_STORAGE_RETRIEVAL_H_

#include "UsrCommonConst.h"
#include "IMediaConsumer.h"
#include "ChannelStorageRetrieval.h"
#include "ProxyThread.h"
#include <vector>
#include <queue>
#include <map>
#include "StorageRetrievalTimer.h"

typedef std::map<int, PChannelStorageRetrieval> PChannelStorageRetrievalMap;
typedef std::vector<PChannelStorageRetrieval>   PChannelStorageRetrievalVec;

#define BROWSE_QUEUE_MAX_SIZE  2

class RobotStorageRetrieval
{
public:
    RobotStorageRetrieval(bool innerCtrl);
    virtual ~RobotStorageRetrieval(void);

    void SetRobotID(const char* robotID);
    const char* GetRobotID()const;

    bool IsWorking();

    virtual void Reset();

public:
    /* 设置回放开始、结束时间，结束时间为 0，表示一直回放 */
    int SetPlaybackTime(uint beginSecond, uint endSecond);

    /* 设置是否跳过空白 */
    int SetSkipBlankSpaceFlag(bool flag);

    /* 设置回放速率 */
    int SetRate(float rate, INT64& frameTimestamp);

    /* 添加通道回放 */
    int AddPlayback(int channelID, PIMediaConsumer consumer);
    int StopPlayback(int channelID);
    int StopAllPlayback();

    /* 时间定位 */
    int LocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime);

    /* 暂停回放 */
    int Pause();

    /* 回放下一帧 */
    int	PlayNextFrame();

    /* 拖动 */
    int BeginBrowse();
    int Browse(uint browseSecond);
    int EndBrowse();

    void SetCBPlaybackStatus(funcCBPlaybackStatus cbFunc, ulong dwUser);

protected:
    virtual PChannelStorageRetrieval GetChannelStorageRetrieval(int channelID) = 0;

    int StartCtrl();
    virtual int DoStartCtrl();

    void StopCtrl(bool forceFlag = false);
    void DoStopCtrl();

    static int RunCtrl(ulong dwUser);
    int RunCtrl();

    int StartRetrieval();
    void StopRetrieval();
    static int RunRetrieval(ulong dwUser);
    int RunRetrieval();

    void Display(int& p_nMaxFrameRate, INT64& p_nNextFrameTime);

    void CalcPlayTime(const int& p_nMaxFrameRate, const INT64& p_nNextFrameTime);

    void CloseAllVideoPlayer();

    void NotifyPlaybackStatus(int status);

    int GetPlaybackMode(float rate);
private:
    virtual int DoSetPlaybackTime(uint beginSecond, uint endSecond)
    {
        return 0;
    }
    virtual int DoSetSkipBlankSpaceFlag(bool flag)
    {
        return 0;
    }
    virtual int DoSetRate(float rate, INT64& frameTimestamp)
    {
        return 0;
    }
    virtual int DoAddPlayback(int channelID)
    {
        return 0;
    }
    virtual int DoStopPlayback(int channelID)
    {
        return 0;
    }
    virtual int DoStopAllPlayback()
    {
        return 0;
    }
    virtual int DoLocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime)
    {
        return 0;
    }
    virtual int DoPause()
    {
        return 0;
    }
    virtual int DoPlayNextFrame()
    {
        return 0;
    }
    virtual int DoBeginBrowse()
    {
        return 0;
    }
    virtual int DoBrowse(uint browseSecond)
    {
        return 0;
    }
    virtual int DoEndBrowse()
    {
        return 0;
    }
    virtual int DoReset()
    {
        return 0;
    }

    virtual int DoRunCtrl()
    {
        return 0;
    }
    virtual int DoRunRetrieval()
    {
        return 0;
    }
protected:
    char                            m_sRobotID[MAX_ROBOT_NUM];
    bool                            m_bIsWorking;
    bool                            m_bInnerCtrl;               //是否内部控制

    TcUnsMutex						m_CtrlMutex;				//open播放任务资源锁
    PProxyThread                    m_CtrlThread;				//打开录像文件的线程，在读线程中去open会导致卡顿
    PChannelStorageRetrievalMap		m_OpenRetrievalMap;         //等待open的播放任务列表，key是ChannelID

    TcUnsMutex						m_RetrievalMutex;			//读数据资源锁
    PProxyThread					m_RetrievalThread;			//读数据线程
    PChannelStorageRetrievalMap		m_ReadRetrievalMap;	//准备就绪的播放任务列表，key是ChannelID
    int								m_nRecordPlaybackCount;	//两个任务列表的总和


    INT64							m_nPlayBackEmptyTime;		//回放任务为空的初始时间，单位：秒

    float							m_fPlayRate;				//播放速率，主要在慢播(0.0< && <1.0)、快进( >1.0)、快退(<0.0)、正常播放(==1.0)，单帧播放(==0.0)
    float							m_fBeforeBrowsePlayRate;	//拖动之前的播放速率，拖动时，会将快进、快退速率设为最大值

    int								m_nMaxFrameRate;			//最大帧率，数据源记录的最大帧率，用来计算读取间隔
    INT64							m_nFrameIntervalTime;		//帧间隔，通过数据源最大帧率计算，单位：毫秒

    bool							m_bPause;					//暂停标识，true表示暂停播放
    bool							m_bSkipBlankSpace;			//跳过空白标记，true表示跳过空白（下一帧时间戳大于当前播放时间超过3秒时认为有空白）

    INT64							m_nCurrentPlayTime;			//当前回放时间,单位：毫秒
    INT64							m_nPlaybackBeginTime;		//开始回放时间,单位：毫秒
    INT64							m_nPlaybackEndTime;			//停止回放时间，在告警录像回放时生效，单位：毫秒

    bool							m_bBrowse;					//拖动标识，ture表示正在拖动、false表示没有拖动
    std::queue<unsigned long>		m_nBrowseTimeQueue;			//拖动过程中设置的时间，单位：秒

    StorageRetrievalTimer			m_objTimer;					//回放线程计时器
    INT64							m_nWaitWasteTime;			//回放线程wait消费的时间
    INT64                           m_nDelayTime;               //上一轮回放延迟的时间


    funcCBPlaybackStatus            m_cbPlaybackStatus;
    ulong                           m_dwUser;
    int                             m_nLastStatus;
    uint							m_nLastPlayTime;			//上一次返回给界面的播放时间，单位：秒
};
typedef RobotStorageRetrieval* PRobotStorageRetrieval;

#endif //_ROBOT_STORAGE_RETRIEVAL_H_