#ifndef _UNS_BUFFER_H_
#define _UNS_BUFFER_H_

#include "UsrCommonConst.h"

class UnsBuffer
{
public:
    UnsBuffer();
    ~UnsBuffer();

    bool Alloc(uint size);

    uchar* GetBuff();
    uint GetSize()const;

    uchar* GetData()const;
    uint GetDataLen()const;
    void SetDataLen(uint dataLen);

    bool Copy(const uchar* data, uint dataLen);
    bool Copy(const UnsBuffer& unsBuffer);

    bool Append(const uchar* data, uint dataLen);
    bool Append(const UnsBuffer& unsBuffer);

    bool Equals(const uchar* data, uint dataLen);
    bool Equals(const UnsBuffer& unsBuffer);

    void Reset();

private:
    UnsBuffer(const UnsBuffer& p_objUnsBuffer);
    UnsBuffer& operator=(const UnsBuffer& p_objUnsBuffer);

    void Free();

private:
    uchar*     m_szBuffer;
    int        m_nSize;
    int        m_nDataLen;
};

#endif //#ifndef _UNS_BUFFER_H_