#ifndef _UNS_ROADBASE_S2E_SESSION_H_
#define _UNS_ROADBASE_S2E_SESSION_H_

#include <map>
#include <queue>
#include "TcUnsSocket.h"
#include "UsrDomain.h"
#include "UnsSocketReadSelect.h"
#include "UnsBuffer.h"
//#include "UnsModuleConst.h"
#include "TcUnsMutex.h"
class UnsRoadbaseS2EMgr;      //定义管理器

class UnsRoadbaseS2ESession
{
public:
    enum TeS2EStatus
    {
        ENM_S2E_IDLE = 0,   //状态：空闲
        ENM_S2E_DISCONNECT, //状态：未连接
        ENM_S2E_USABLE,     //状态：可用
        ENM_S2E_BUSY,       //状态：忙，占用
        ENM_S2E_ERROR       //状态：错误
    };
    enum TeS2EActionType
    {
        ENM_S2E_ACTION_IDLE = 0,        //操作:空闲
        ENM_S2E_ACTION_DISCONNECT,      //操作:断开连接
        ENM_S2E_ACTION_CONNECT,         //操作:连接
        ENM_S2E_ACTION_CTRL,            //操作:控制
        ENM_S2E_ACTION_READ             //操作:获取状态
    };

    UnsRoadbaseS2ESession(void);
    virtual ~UnsRoadbaseS2ESession(void);
    void Init(UnsRoadbaseS2EMgr*s2eMgr, const TsRoadbaseS2E& roadbaseS2E);
 
    uchar GetS2EStatus();
    int CheckSession(const INT64& currMsec);
    int HandleEvent(TsSocketEventSet& event, const INT64& currMsec);
    int SetS2E(const TsRoadbaseS2E& roadbaseS2E);
    int DelS2E();
    int Disconnect();
   
private:
    int Connect(const INT64& currMsec);
    int Disconnect(const INT64& currMsec);
    int DisconnectUns(const INT64& currMsec);
    int ActivateS2EProxy(const INT64& currMsec);

    //int Connect

    int ReadRoadbaseStatus(const INT64& currMsec);
    int RoadbaseDisconnect();
    UnsRoadbaseS2ESession(const UnsRoadbaseS2ESession& p_objUnsRoadbaseS2ESession);
    UnsRoadbaseS2ESession& operator=(const UnsRoadbaseS2ESession& p_objUnsRoadbaseS2ESession);

private:
    UnsRoadbaseS2EMgr*      m_s2eMgr;           //管理器对象
    TcUnsSocket             m_s2eSocket;        //连接转换器的socket
    TcUnsSocket             m_unsSocket;        //连接转换器的socket
    TeS2EStatus             m_unsStatus;       //服务器是否连接成功，TeS2EStatus
    TsRoadbaseS2E           m_roadbaseS2E;      //路基设备信息
    TcUnsMutex              m_mutex;            //转换器锁
    TeS2EStatus             m_s2eStatus;                    //S2E状态，TeS2EStatus
    uchar                   m_actionType;                   //S2E的操作类型，TeS2EActionType
    INT64                   m_nLastActiveMsec;              //S2E上一次操作的时间，单位：毫秒
    ushort                  m_nS2ETimeoutMsec;              //S2E操作的超时时间,单位：毫秒
    ushort                  m_nS2EReconnectIntervalMsec;    //S2E重连间隔,单位：毫秒
  
    UnsBuffer               m_sendBuff;                 //发送缓存
    UnsBuffer               m_recvBuff;                 //接收缓存
    short                   m_nWaitS2EResp;             //等待转换器应答       
    uchar                   m_uAddr;
};

typedef UnsRoadbaseS2ESession* PUnsRoadbaseS2ESession;
typedef std::map<ushort, PUnsRoadbaseS2ESession> PUnsRoadbaseS2ESessionMap;  //map<s2eid, s2e>
typedef std::map<SOCKETHANDLE, PUnsRoadbaseS2ESession> SocketS2ESessionV2Map;

#endif //_UNS_ROADBASE_S2E_SESSION_H_