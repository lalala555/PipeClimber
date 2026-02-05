#include "UnsRingBuffer.h"
//#include "UnsOutputDebug.h"

UnsRingBuffer::UnsRingBuffer()
    : m_szBuffer(NULL)
    , m_nBufferSize(0)
    , m_nWriteIndex(0)
    , m_nReadIndex(0)
    , m_nBytesCanRead(0)
{
}
UnsRingBuffer::~UnsRingBuffer()
{
    if (NULL != m_szBuffer)
    {
        delete[] m_szBuffer;
        m_szBuffer = NULL;
    }
    m_nBufferSize = 0;
}

void UnsRingBuffer::Init(int buffSize)
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_nBufferSize < buffSize)
    {
        if (m_nBufferSize > 0)
            delete[] m_szBuffer;

        m_szBuffer = new uchar[buffSize];
        if (!m_szBuffer)
            return;

        m_nBufferSize = buffSize;
    }
    m_nWriteIndex = 0;
    m_nReadIndex = 0;
    m_nBytesCanRead = 0;
}

int UnsRingBuffer::Write(uchar* src, int size)
{
    if (!src || size == 0)
        return 0;

    //unsOutputDebug("wwwwwwww %s %d {{{{{{{{{{{{{{{{{{\n", __FUNCTION__, __LINE__);
    LOCK_UNSMUTEX(m_mutex);
    int bytesCanWrite = size < m_nBufferSize - m_nBytesCanRead ? size : (m_nBufferSize - m_nBytesCanRead);

    if (bytesCanWrite <= m_nBufferSize - m_nWriteIndex)
    {
        memcpy(m_szBuffer + m_nWriteIndex, src, bytesCanWrite);
        m_nWriteIndex += bytesCanWrite;
        if (m_nWriteIndex == m_nBufferSize)
            m_nWriteIndex = 0;
    }
    else
    {
        int room = m_nBufferSize - m_nWriteIndex;
        memcpy(m_szBuffer + m_nWriteIndex, src, room);
        int left = bytesCanWrite - room;
        memcpy(m_szBuffer, src + room, left);
        m_nWriteIndex = left;
    }
    m_nBytesCanRead += bytesCanWrite;
    //unsOutputDebug("wwwwwwww %s %d size=%d wLen=%d CanRead=%d }}}}}}}}}}}}}}}}}\n", __FUNCTION__, __LINE__, size, bytesCanWrite, m_nBytesCanRead);
    return bytesCanWrite;
}

int UnsRingBuffer::Read(uchar* dst, int size)
{
    if (!dst || size == 0)
        return 0;

    //unsOutputDebug("rrrrrrrr %s %d {{{{{{{{{{{{{{{{{{\n", __FUNCTION__, __LINE__);
    LOCK_UNSMUTEX(m_mutex);
    if (0 >= m_nBytesCanRead)
        return 0;

    int bytesRead = size < m_nBytesCanRead ? size : m_nBytesCanRead;
    if (bytesRead <= m_nBufferSize - m_nReadIndex)
    {
        memcpy(dst, m_szBuffer + m_nReadIndex, bytesRead);
        m_nReadIndex += bytesRead;
        if (m_nReadIndex == m_nBufferSize)
            m_nReadIndex = 0;
    }
    else
    {
        int bytesHead = m_nBufferSize - m_nReadIndex;
        memcpy(dst, m_szBuffer + m_nReadIndex, bytesHead);
        int bytesTail = bytesRead - bytesHead;
        memcpy(dst + m_nReadIndex, m_szBuffer, bytesTail);
        m_nReadIndex = bytesTail;
    }
    m_nBytesCanRead -= bytesRead;
    //unsOutputDebug("rrrrrrrr %s %d size=%d rLen=%d CanRead=%d }}}}}}}}}}}}}}}}}\n", __FUNCTION__, __LINE__, size, bytesRead, m_nBytesCanRead);
    return bytesRead;
}