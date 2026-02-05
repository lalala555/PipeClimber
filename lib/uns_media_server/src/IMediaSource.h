#ifndef _I_MEDIA_SOURCE_H_
#define _I_MEDIA_SOURCE_H_

#include "TcUnsThread.h"
#include "IMediaBase.h"
#include "UsrDomain.h"
#include "TimestampCorrect.h"
#include <vector>
#include "TcUnsSocket.h"

typedef std::vector<PIMediaConsumer>	PIMediaConsumerVec;

#define MAX_CONSUMER_NUM	8	//每个数据源最多的消费者个数

/************************************************************************
数据源状态
************************************************************************/
enum TeMediaSourceStatus
{
    ENM_MEDIA_SOURCES_STATUS_IDLE	= 0,	//空闲
    ENM_MEDIA_SOURCES_STATUS_CONNECT,		//连接
    ENM_MEDIA_SOURCES_STATUS_CONNECTED,		//连接上
    ENM_MEDIA_SOURCES_STATUS_END		    //结束
};

//回放类型
#define RETRIEVAL_MODE_PLAYBACK   0
#define RETRIEVAL_MODE_BACKUP     1

class IRobotMediaSource;
class IMediaSource : public TcUnsThread
{
    friend class IRobotMediaSource;
public:
    IMediaSource();
    virtual ~IMediaSource(void);

    TeMediaSourceStatus GetStatus()const;
    void SetRobotMediaSource(IRobotMediaSource* robotMediaSource);
    void SetMediaSourceID(const TsMediaSourceID& mediaSourceID);
    const TsMediaSourceID& GetMediaSourceID()const;

    void SetMediaSensitivity(ushort sencond);
    void SetStreamKeeping(bool keepingFlag);
    void EnableRtmp();
    int GetMediaStatus();

    void SetConnectInterval(ushort connectIntervalMsec);
    virtual void SetDataChannel(const TcUnsSocket& mediaSocket) {}

    int AddConsumer(const PIMediaConsumer pConsumer);
    void DeleteConsumer(const int consumerID);
	void CloseConsumer(const int consumerID);
    int StartTalkback(const int consumerID);
    int StopTalkback(const int consumerID);

    virtual void BackChannel(const TsMediaFrame* frame) {};
    bool IsClose();
protected:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread(void);

    virtual int ConnectIPC() = 0;
    virtual int DisconnectIPC();

    virtual void AfterConnectIPC();

    virtual int ReadMediaData();

    virtual short GetBackupMode();

    int CheckMediaSource();
    bool CheckConsumerEmpty();
    virtual bool IsBackChannelSupported()
    {
        return true;
    }
    virtual void BeforeTalkback() {}
    virtual void AfterTalkback() {}
protected:
    virtual void ConsumerMediaFrame(const TsMediaFrame* frame);

protected:
    TcUnsMutex						m_mutex;			//资源锁
    TeMediaSourceStatus				m_Status;		//数据源状态，见TeMediaSourceStatus

    TsMediaSourceID					m_MediaSourceID;	//数据源ID

    PIMediaConsumerVec				m_MediaConsumerVec;

    INT64							m_nConsumerEmptyTime;	//消费者空闲时间
    int								m_nCheckTime;			//检测时间
    unsigned short					m_nConnectIntervalMsec;	//重连间隔，单位毫秒，失败后递增，最多5秒
    ushort                          m_nConnectWaitCnt;      //连接等待计数

    bool							m_bFirstFrame;

    INT64							m_nLastFrameTimestamp;	//收到的最后一帧时间戳
    INT64							m_nCheckFrameTimestamp;	//上一次检测时的帧时间戳

    TcTimestampCorrect				m_TimestampCorrect;		//时间戳校正工具

    IRobotMediaSource*              m_robotMediaSource;
    int                             m_nLastStatus;          //上一次上报的状态
    ushort                          m_nMediaSensitivity;    //灵敏度, 秒
    ushort                          m_nCheckInterval;       //检测频率, (m_nMediaSensitivity * 1000 / 40 / 2)
    bool                            m_bStreamKeepingFlag;   //保持流
    bool                            m_bEnableRtmp;

    bool							m_bLogConnectFailed;    //是否记录连接失败

    bool                            m_bTalkback;            //对讲启用标记
    int                             m_nTalkbackConsumerID;  //对讲消费者的ID
	bool                            m_bCloseing;            //
	int                             m_nCloseConsumerID;
};

#endif // _I_MEDIA_SOURCE_H_

