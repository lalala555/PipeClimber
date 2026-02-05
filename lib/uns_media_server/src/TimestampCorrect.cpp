#include "TimestampCorrect.h"
#include "TcUnsTime.h"
#include "UsrDomain.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"

char* TimeCache::operator()()
{
    sprintf(_buff, "ipc:%7lld frame:%7lld sys:%7lld", _tIpc, _tFrame, _tSys);
    return _buff;
}

//根据帧率计算帧间隔
INT64 TcTimestampCorrect::roundFrameTimestampInterval(unsigned short frameRate)
{
    if (0 == frameRate)
        return 0;

    INT64 nTmpInterval = 10000 / frameRate;	// 1000 * 10
    INT64 nInterval = nTmpInterval / 10;
    if (nTmpInterval % 10 >= 5)
        nInterval += 1;

    return nInterval;
}

TcTimestampCorrect::TcTimestampCorrect(void)
{
    m_nChannelID = 0;
}

TcTimestampCorrect::~TcTimestampCorrect(void)
{
}

void TcTimestampCorrect::initTimeStamp(const INT64 currentTime)
{
    reset();
    m_last._tFrame = currentTime;
    m_last._tSys = currentTime;
}


void TcTimestampCorrect::setChannelID(int channelID)
{
    m_nChannelID = channelID;
}

void TcTimestampCorrect::reset()
{
    m_frist.reset();
    m_last.reset();
    m_adjust.reset();
    m_nFrameCnt = 0;
    m_nMinDeltaIpcFrame = 40;
}

INT64 TcTimestampCorrect::calculateTimestamp(unsigned short frameRate, INT64 ipcTimestamp)
{
    m_nFrameCnt++;
    //第一帧
    if (0 == m_last._tIpc)
    {
        m_last._tIpc = ipcTimestamp;
        m_frist = m_last;
        m_adjust = m_last;

        return m_last._tFrame;
    }

    INT64 nDeltaIpcTime = ipcTimestamp - m_last._tIpc;
    if (nDeltaIpcTime <= 0)
    {
        //当帧间隔 <= 0时，取上一帧时间戳 + 最小的帧间隔
        m_last._tFrame += m_nMinDeltaIpcFrame;
    }
    else
    {
        //当帧间隔 > 0时，取上一帧时间戳 + 当前帧间隔
        m_last._tFrame += nDeltaIpcTime;

        //保存最小的帧间隔
        if (0 == m_nMinDeltaIpcFrame || m_nMinDeltaIpcFrame > nDeltaIpcTime)
            m_nMinDeltaIpcFrame = nDeltaIpcTime;
    }

    m_last._tIpc = ipcTimestamp;
    AdjustTimestamp(ipcTimestamp);
    if (m_nAdjustTime != 0)
    {
        INT64 nTmp = m_nAdjustTime > 0 ? 1 : -1;
        m_last._tFrame += nTmp;
        m_nAdjustTime -= nTmp;
    }
    if (0 == m_nFrameCnt)
        unsOutputDebug("adjust:%4lld delta:%s\n", m_nAdjustTime, (m_last - m_frist)());

    return m_last._tFrame;
}

void TcTimestampCorrect::AdjustTimestamp(const INT64& ipcTimestamp)
{
    if (m_nFrameCnt < 250)
        return;
    m_nFrameCnt = 0;

    INT64 nCurrSysTime = TcUnsTime::GetMilliseconds();
    m_last._tSys = nCurrSysTime;

    TimeCache delta;
    delta._tIpc = ipcTimestamp - m_adjust._tIpc;
    //delta._tFrame = nCurrSysTime - m_adjust._tFrame;
    delta._tSys = nCurrSysTime - m_adjust._tSys;

    m_nAdjustTime = delta._tSys - delta._tIpc;
    if (m_nAdjustTime > 250)
    {
		unsOutputDebug( "adjust:%4lld\n", m_nAdjustTime);
        m_nAdjustTime = 0;
        m_last._tFrame = nCurrSysTime;
    }

    m_adjust._tIpc = ipcTimestamp;
    m_adjust._tFrame = nCurrSysTime;
    m_adjust._tSys = nCurrSysTime;
}
