#ifndef _CLIENT_CHANNEL_RETRIEVAL_SOURCE_H_
#define _CLIENT_CHANNEL_RETRIEVAL_SOURCE_H_

#include "UnsMediaSource.h"
#include "ClientConsumer.h"

class ClientRobotRetrievalSource;


enum TeRetrievalStatus
{
    RETRIEVAL_IDLE = 0,   //状态：空闲
    RETRIEVAL_DISCONNECT, //状态：未连接
    RETRIEVAL_CONNECTED,  //状态：已连接
    RETRIEVAL_END,        //状态：结束
    RETRIEVAL_ERROR       //状态：错误
};

class ClientChannelRetrievalSource : public UnsMediaSource
{
public:
    ClientChannelRetrievalSource(void);
    virtual ~ClientChannelRetrievalSource(void);

    void SetRobotSource(ClientRobotRetrievalSource* robotSource);

    void SetDisplayTimestamp(const INT64& msec);
    void SetDisplayRate(float rate);
	void Pause();
    void SetSkipBlankSpace(bool skipBlankSpace);
    void SetLocateTimestamp(const INT64& locateMsec);
    void SetBackupMode(short mode);
    virtual short GetBackupMode();

    void SetConsumer(PClientConsumer consumer);
    void ReleaseConsumer();
    bool IsBackupOver();
    INT64 GetBackupTime();
	void StopChannel();
protected:
    virtual int ConnectIPC();
    virtual int DisconnectIPC();
    virtual int ReadMediaData();
    virtual void ConsumerMediaFrame(const TsMediaFrame* frame);

private:
    ClientChannelRetrievalSource(const ClientChannelRetrievalSource& p_objClientChannelRetrievalSource);
    ClientChannelRetrievalSource& operator=(const ClientChannelRetrievalSource& p_objClientChannelRetrievalSource);

private:
    ClientRobotRetrievalSource*     m_robotSource;

    PClientConsumer m_clientConsumer;       //回放消费者
    INT64           m_displayTimestamp;     //播放的时间戳
    float           m_displayRate;          //播放的速率
    bool            m_bSkipBlankSpace;      //是否跳过空白

    bool            m_bHaveData;            //是否有数据缓存
	bool            m_bPause;               //暂停
    bool            m_bLocate;              //是否定位
    INT64           m_nLocateMsec;          //定位到的时间
    short           m_nRecordMode;          //备份模式
    bool            m_nBackupOver;          //备份结束

};
typedef ClientChannelRetrievalSource* PClientChannelRetrievalSource;

#endif //_CLIENT_CHANNEL_RETRIEVAL_SOURCE_H_