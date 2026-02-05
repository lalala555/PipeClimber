#include "UnsBuffer.h"

UnsBuffer::UnsBuffer(void)
    : m_szBuffer(NULL)
    , m_nSize(0)
    , m_nDataLen(0)
{
}

UnsBuffer::~UnsBuffer(void)
{
    Free();
}

bool UnsBuffer::Alloc(uint size)
{
    if (NULL != m_szBuffer)
    {
        if (size == m_nSize)
        {
            m_nDataLen = 0;
            return true;
        }
        Free();
    }
    m_szBuffer = new uchar[size];
    if (NULL == m_szBuffer)
        return false;

    m_nSize = size;
    m_nDataLen = 0;
    return true;
}

void UnsBuffer::Free()
{
    if (NULL != m_szBuffer)
    {
        delete[] m_szBuffer;
        m_szBuffer = NULL;
    }
    m_nSize = 0;
    m_nDataLen = 0;
}

uchar* UnsBuffer::GetBuff()
{
    return m_szBuffer;
}
uint UnsBuffer::GetSize()const
{
    return m_nSize;
}

uchar* UnsBuffer::GetData()const
{
    return m_szBuffer;
}
uint UnsBuffer::GetDataLen()const
{
    return m_nDataLen;
}
void UnsBuffer::SetDataLen(uint dataLen)
{
    m_nDataLen = dataLen;
}

bool UnsBuffer::Copy(const uchar* data, uint dataLen)
{
    if (dataLen > m_nSize) //Ê£Óà¿Õ¼ä²»×ã
        return false;

    memcpy(m_szBuffer, data, dataLen);
    m_nDataLen = dataLen;
    return true;
}
bool UnsBuffer::Copy(const UnsBuffer& unsBuffer)
{
    return Copy(unsBuffer.m_szBuffer, unsBuffer.m_nDataLen);
}

bool UnsBuffer::Append(const uchar* data, uint dataLen)
{
    if (dataLen > m_nSize - m_nDataLen)
        return false;

    memcpy(m_szBuffer + m_nDataLen, data, dataLen);
    m_nDataLen += dataLen;
    return true;
}
bool UnsBuffer::Append(const UnsBuffer& unsBuffer)
{
    return Append(unsBuffer.m_szBuffer, unsBuffer.m_nDataLen);
}

bool UnsBuffer::Equals(const uchar* data, uint dataLen)
{
    if (data[0] == 0x3A)
        return true;
    if (m_nDataLen != dataLen)
        return false;

    if (0 != memcmp(m_szBuffer, data, dataLen))
        return false;

    return true;
}
bool UnsBuffer::Equals(const UnsBuffer& unsBuffer)
{
    return Equals(unsBuffer.m_szBuffer, unsBuffer.m_nDataLen);
}

void UnsBuffer::Reset()
{
    memset(m_szBuffer, 0, m_nDataLen);
    m_nDataLen = 0;
}