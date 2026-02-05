#ifndef _CLIENT_CONSUMER_H_
#define _CLIENT_CONSUMER_H_

#include "IMediaConsumer.h"
#include "USRPlayer.h"
#include "UsrCommonConst.h"

class ClientConsumer : public IMediaConsumer
{
public:
    ClientConsumer(void);
    virtual ~ClientConsumer(void);

    int OpenPlayer(ulong playWnd);
    int OpenPlayer(funcCallbackFormat cbFormat, funcCallbackGetCache cbGetCache, funcCallbackDisplay cbDisplay);
    void ClosePlayer();
    USRPlayer* GetPlayer();

    virtual void Consume(const TsMediaFrame* pmediaFrame);
    virtual void StopConsume();

    int AudioOn();
    int AudioOff();

    int StartTalkback();
    int StopTalkback();

    void InitBackup(const char* backupfile);
    void CloseBackup();

    void SetCBPlayStatus(funcCBPlayStatus cbFun, ulong dwUser);

    virtual void Reset();
private:
    void NotifyPlayStatus(int frameType, int status);
    ClientConsumer(const ClientConsumer& p_objClientConsumer);
    ClientConsumer& operator=(const ClientConsumer& p_objClientConsumer);

    static void __stdcall CallbackCaptureAudio(const char* audioData, unsigned int dataLen, unsigned long dwUser);
    void CaptureAudio(const char* audioData, unsigned int dataLen);

private:
    USRPlayer       m_player;
    bool            m_bPlayerOpen;

    funcCBPlayStatus    m_CBPlaybackStatus;
    ulong               m_dwUser;
    int                 m_nLastStatus;
    ushort			    m_nBackupConsumerFlag;
};
typedef ClientConsumer* PClientConsumer;

#endif //_CLIENT_CONSUMER_H_