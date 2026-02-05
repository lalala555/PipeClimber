#ifndef _UNS_RING_BUFFER_H_
#define _UNS_RING_BUFFER_H_

#include "TcUnsMutex.h"
#include "UsrCommonConst.h"

class UnsRingBuffer
{
public:
    UnsRingBuffer();
    ~UnsRingBuffer();

    void Init(int buffSize);

    int Write(uchar* src, int size);

    int Read(uchar* dst, int size);
private:
    TcUnsMutex m_mutex;
    uchar*     m_szBuffer;
    int        m_nBufferSize;
    int        m_nReadIndex;
    int        m_nWriteIndex;
    int        m_nBytesCanRead;
};

#endif //_UNS_RING_BUFFER_H_