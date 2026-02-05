#ifndef _UNS_CIRCLE_BUFFER_H_
#define _UNS_CIRCLE_BUFFER_H_

#include "UsrCommonConst.h"
#include "TcUnsMutex.h"

class UnsCircleBuffer
{
public:
    UnsCircleBuffer(uint buffSize);
    virtual ~UnsCircleBuffer(void);

    char* GetReadBuff();
    char* GetWriteBuff(uint getSize);

    void UpdateReadPos(uint readLen);
    void UpdateWritePos(uint writeLen);

    void Reset();

private:
    UnsCircleBuffer(const UnsCircleBuffer& p_objUnsCircleBuffer);
    UnsCircleBuffer& operator=(const UnsCircleBuffer& p_objUnsCircleBuffer);

private:
    TcUnsMutex      m_mutex;
    char*           m_pszHead;
    uint            m_nBuffSize;

    char*           m_pszRead;
    char*           m_pszWrite;
    char*           m_pszTail;
};

#endif //_UNS_CIRCLE_BUFFER_H_