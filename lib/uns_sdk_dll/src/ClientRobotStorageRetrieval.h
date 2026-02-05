#ifndef _CLIENT_ROBOT_STORAGE_RETRIEVAL_H_
#define _CLIENT_ROBOT_STORAGE_RETRIEVAL_H_

#include "RobotStorageRetrieval.h"
#include "ClientChannelStorageRetrieval.h"
#include "TcInetAddr.h"
#include "ClientSdkSession.h"

class ClientRobotStorageRetrieval : public RobotStorageRetrieval
{
public:
    ClientRobotStorageRetrieval(void);
    virtual ~ClientRobotStorageRetrieval(void);
    
    void SetUnsAddr(const char* unsIP, const int unsPort);

    void SetLoginUser(const char* name, const char* pwd);
    
    void SetTimeout(int timeout);
    
    void SetConnectInterval(int interval);
        
private:    
    virtual PChannelStorageRetrieval GetChannelStorageRetrieval(int channelID);

    virtual int DoSetRate(float rate, INT64& frameTimestamp);
    virtual int DoAddPlayback(int channelID);
    virtual int DoStopPlayback(int channelID);
    virtual int DoStopAllPlayback();
    virtual int DoLocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime);
    virtual int DoPause();
    virtual int DoPlayNextFrame();
    virtual int DoBeginBrowse();
    virtual int DoBrowse(uint browseSecond);
    virtual int DoEndBrowse();
    virtual int DoReset();

    virtual int DoStartCtrl();
    virtual int DoRunCtrl();

private:
    ClientChannelStorageRetrieval       m_arrChannelStorageRetrieval[MAX_IPC_NUM];

    ClientSdkSession                    m_Session;             //¿ØÖÆÍ¨ÐÅ
    int                                 m_nConnectInterval;
};

#endif //_CLIENT_ROBOT_STORAGE_RETRIEVAL_H_