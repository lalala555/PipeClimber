#ifndef _CLIENT_ROBOT_RETRIEVAL_SOURCE_H_
#define _CLIENT_ROBOT_RETRIEVAL_SOURCE_H_

#include "ClientChannelRetrievalSource.h"
#include "ClientSdkSession.h"
#include "ProxyThread.h"
#include "ClientConsumer.h"
#include "StorageRetrievalTimer.h"
#include <map>

typedef std::map<int, PClientChannelRetrievalSource> PClientChannelRetrievalSourceMap;

class ClientRobotRetrievalSource
{
public:
    friend class ClientChannelRetrievalSource;

    ClientRobotRetrievalSource(void);
    virtual ~ClientRobotRetrievalSource(void);

    void SetRobotID(const char* robotID);
    bool IsWorking();

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetLoginUser(const char* name, const char* pwd);
    void SetTimeout(int timeoutMsec);
    void SetConnectInterval(int intervalMsec);

    void SetCBPlaybackStatus(funcCBPlaybackStatus cbFunc, INT64 dwUser);
    int SetPlaybackTime(uint beginSecond, uint endSecond);
    int SetSkipBlankSpaceFlag(bool flag);
    int SetRate(float rate);
    int AddPlayback(int channelID, PClientConsumer consumer);
    int StopPlayback(int channelID);
    int StopAllPlayback();
    int LocateTime(uint second);
    int Pause();
    int	PlayNextFrame();
    void SetPlayBackmode(ushort playbackmode);

    virtual void Reset();

private:
    int StartSession();

    virtual int DoAddPlayback(int channelID, TcUnsSocket& mediaSocket);
    virtual int DoStopPlayback(int channelID);
    virtual int DoStopAllPlayback();
    virtual int DoLocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime);

    static int CtrlThread(ulong dwUser);
    int CtrlThread();

    int CtrlPlayback();
    int CtrlBackup();

    void CalcPlayTime();
    void Display();
    void NotifyPlaybackStatus(int status, ushort channelID);

private:
    /* 用户设置参数 */
    char                    m_sRobotID[MAX_ROBOT_NUM];  //机器人ID
    int                     m_nConnectInterval;         //重连间隔
    funcCBPlaybackStatus    m_cbPlaybackStatus;         //回放状态回调
    INT64                   m_dwUser;                   //状态回调用户数据
    INT64					m_nPlaybackBeginTime;		//开始回放时间,单位：毫秒
    INT64					m_nPlaybackEndTime;			//停止回放时间，在告警录像回放时生效，单位：毫秒
    //bool					m_bSkipBlankSpace;			//跳过空白标记，true表示跳过空白（下一帧时间戳大于当前播放时间超过3秒时认为有空白）
    float					m_fPlayRate;				//播放速率，主要在慢播(0.0< && <1.0)、快进( >1.0)、快退(<0.0)、正常播放(==1.0)，单帧播放(==0.0)
    bool					m_bPause;					//暂停标识，true表示暂停播放

private:
    /* 会话控制参数 */
    ClientSdkSession        m_Session;                  //控制会话

private:
    /* 内部定义参数 */
    TcUnsMutex				m_CtrlMutex;				      //资源锁
    PProxyThread            m_CtrlThread;				      //打开录像文件的线程，在读线程中去open会导致卡顿

    bool                            m_bIsWorking;                                  //是否被占用
    INT64							m_nCurrentPlayTime;			                   //当前回放时间,单位：毫秒
    INT64                           m_nCurrentBackupTime[MAX_IPC_NUM];             //当前备份时间,单位：毫秒
    ClientChannelRetrievalSource    m_arrChannelSource[MAX_IPC_NUM];               //回放通道

    StorageRetrievalTimer			m_objTimer;					//回放线程计时器
    INT64							m_nWaitWasteTime;			//回放线程wait消费的时间
    INT64                           m_nDelayTime;               //上一轮回放延迟的时间
    INT64                           m_nFrameIntervalTime;       //帧间隔时间

    int                             m_nLastStatus[MAX_IPC_NUM];
    INT64                           m_nLastPlayTime[MAX_IPC_NUM];
    ushort							m_nPlaybackMode;
};

#endif //_CLIENT_ROBOT_RETRIEVAL_SOURCE_H_