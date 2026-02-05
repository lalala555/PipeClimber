#ifndef _TC_TIMESTAMP_CORRECT_H_
#define _TC_TIMESTAMP_CORRECT_H_

#include "UsrCommonConst.h"
class TimeCache
{
public:
    TimeCache() : _tIpc(0), _tFrame(0), _tSys(0)
    {
        memset(_buff, 0, 64);
    }
    TimeCache operator-(const TimeCache& t)
    {
        TimeCache cache;
        cache._tIpc = _tIpc - t._tIpc;
        cache._tFrame = _tFrame - t._tFrame;
        cache._tSys = _tSys - t._tSys;
        return cache;
    }
    char* operator()();
    TimeCache& operator=(const TimeCache& t)
    {
        if (this == &t)
            return *this;

        _tIpc = t._tIpc;
        _tFrame = t._tFrame;
        _tSys = t._tSys;
        return *this;
    }
    void reset()
    {
        _tFrame = 0;
        _tIpc = 0;
        _tSys = 0;
    }

    INT64   _tIpc; //帧时间
    INT64   _tFrame; //系统时间
    INT64   _tSys;

    char   _buff[64];
};

class TcTimestampCorrect
{
public:
    TcTimestampCorrect(void);
    ~TcTimestampCorrect(void);

    //初始化时间戳
    void initTimeStamp(const INT64 currentTime);

    void setChannelID(int channelID);
    //根据秒来计算时间戳
    INT64 calculateTimestamp(unsigned short frameRate, INT64 ipcTimestamp);

    //重置时间戳算法
    void reset();

    static INT64 roundFrameTimestampInterval(unsigned short frameRate);

private:
    void AdjustTimestamp(const INT64& ipcTimestamp);

private:
    int             m_nChannelID;
    TimeCache       m_frist;
    TimeCache       m_last;
    TimeCache       m_adjust;

    int             m_nFrameCnt;
    INT64           m_nMinDeltaIpcFrame;
    INT64           m_nAdjustTime;
};

#endif // _TC_TIMESTAMP_CORRECT_H_




