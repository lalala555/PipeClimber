#ifndef _I_MEDIA_SOURCE_MGR_V2_H_
#define _I_MEDIA_SOURCE_MGR_V2_H_

#include "TcUnsMutex.h"
#include <string>
#include <map>
#include "IRobotMediaSource.h"
#include "TcUnsThread.h"
#include "UsrCommonConst.h"

typedef std::map<std::string, PIRobotMediaSource> PIRobotMediaSourceMap;

class IMediaSourceMgrV2 : public TcUnsThread
{
    friend class IRobotMediaSource;
public:
    IMediaSourceMgrV2(void);
    virtual ~IMediaSourceMgrV2(void);

    virtual void SetMediaSensitivity(ushort sencond) = 0;
    virtual void SetStreamKeeping(bool keepingFlag) = 0;
    void SetCallbackMediaStatus(funcCBMediaStatusV2 cbFun, ulong dwUser);

    /************************************************************************
    * 方法概述：
    *		请求流
    * 输入参数：
    *		mediaSourceID	:	媒体源ID
    *		pConsumer		:	消费者
    * 说    明：
    *		根据媒体源ID确定媒体源，若不存在，则创建；若已存在，则将消费者加入媒体源。
    ************************************************************************/
    int InitMedia(const TsMediaSourceID& mediaSourceID, const PIMediaConsumer pConsumer);

    /************************************************************************
    * 方法概述：
    *		停止流
    * 说    明：
    *		从数据源中删除对应消费者
    ************************************************************************/
    void UninitMedia(const TsMediaSourceID& mediaSourceID, const int consumerID);

    int GetMediaStatus(const char* robotID, TsRobotMediaStatus& mediaStatus);
    void UpdateMediaStatus(const char* robotID);
protected:
    //virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();

    virtual int Thread();

    void CheckMediaStatus();
    virtual void CheckMediaSource() {}

    void DeleteRobot(const char* robotID);

private:
    virtual PIRobotMediaSource GetMediaSource(const char* robotID) = 0;
    void NotifyMediaStatus(const TsRobotMediaStatus& mediaStatus);
private:
    IMediaSourceMgrV2(const IMediaSourceMgrV2&);

protected:
    TcUnsMutex						m_mutex;			//资源锁
    PIRobotMediaSourceMap			m_MediaSourceMap;	//正在工作的数据源，指针列表

    ushort                          m_nMediaSensitivity;

    funcCBMediaStatusV2             m_cbMediaStatus;
    ulong                           m_dwUser;
};
typedef IMediaSourceMgrV2* PIMediaSourceMgrV2;

#endif // _I_MEDIA_SOURCE_MGR_V2_H_

