#include "UnsCircleBuffer.h"
#include <stdio.h>
#include "UnsOutputDebug.h"

UnsCircleBuffer::UnsCircleBuffer(uint buffSize)
    : m_pszHead(NULL)
    , m_nBuffSize(buffSize)
    , m_pszRead(m_pszHead)
    , m_pszWrite(m_pszHead)
    , m_pszTail(m_pszHead)
{
    m_pszHead = new char[buffSize];
    Reset();
}

UnsCircleBuffer::~UnsCircleBuffer(void)
{
    if (NULL != m_pszHead)
    {
        delete [] m_pszHead;
        m_pszHead = 0;
    }
}

void UnsCircleBuffer::Reset()
{
    m_pszRead = m_pszHead;
    m_pszWrite = m_pszHead;
    m_pszTail = m_pszHead;
}

char* UnsCircleBuffer::GetReadBuff()
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_pszRead == m_pszTail)
    {
        if (m_pszRead > m_pszWrite)
        {
            m_pszRead = m_pszHead;
            m_pszTail = m_pszWrite;
            if (m_pszRead == m_pszTail)
            {
                //unsOutputDebug("%p %s %d w:%d r:%d t:%d\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead);
                return NULL;
            }
        }
        else
        {
            //unsOutputDebug("%p %s %d w:%d r:%d t:%d\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead);
            return NULL;
        }
    }

    //unsOutputDebug("%p %s %d w:%d r:%d t:%d\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead);
    return m_pszRead;
}

void UnsCircleBuffer::UpdateReadPos(uint readLen)
{
    //读完数据后更新读的位置
    LOCK_UNSMUTEX(m_mutex);
    m_pszRead += readLen;
    //unsOutputDebugMsec("%p %s %d w:%d r:%d t:%d, readLen:%u\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, readLen);
}

char* UnsCircleBuffer::GetWriteBuff(uint getSize)
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_pszRead == m_pszTail && m_pszTail == m_pszWrite)
        Reset();

    if (m_pszRead > m_pszWrite && m_pszRead == m_pszTail)
    {
        //unsOutputDebug("%p %s %d w:%d r:%d t:%d getSize:%u\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, getSize);
        m_pszRead = m_pszHead;
        m_pszTail = m_pszWrite;
    }

    //判断尾部空间是否足够
    if (m_pszRead > m_pszWrite)
    {
        uint nTailLeftLen = m_pszRead - m_pszWrite;
        if (nTailLeftLen < getSize)
        {
            //unsOutputDebug("%p %s %d w:%d r:%d t:%d TailLeft:%u < getSize:%u\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, nTailLeftLen, getSize);
            return NULL;
        }
    }
    else
    {
        uint nTailLeftLen = m_pszHead + m_nBuffSize - m_pszWrite;
        if (nTailLeftLen < getSize)
        {
            //判断头部空间是否足够
            uint nHeadLeftLen = m_pszRead - m_pszHead;
            if (nHeadLeftLen < getSize)
            {
                //unsOutputDebug("%p %s %d w:%d r:%d t:%d HeadLeft:%u < getSize:%u\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, nHeadLeftLen, getSize);
                return NULL;
            }

            m_pszWrite = m_pszHead;
        }
    }

    //unsOutputDebugMsec("%p %s %d w:%d r:%d t:%d getSize:%u\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, getSize);
    return m_pszWrite;
}
void UnsCircleBuffer::UpdateWritePos(uint writeLen)
{
    //写数据完成后更新写的位置
    LOCK_UNSMUTEX(m_mutex);
    m_pszWrite += writeLen;

    //更新数据尾
    if (m_pszTail <= m_pszWrite)
        m_pszTail = m_pszWrite;
    else
    {
        if (m_pszRead == m_pszTail)
        {
            m_pszRead = m_pszHead;
            m_pszTail = m_pszWrite;
        }
    }
    //unsOutputDebug("%p %s %d w:%d r:%d t:%d, writeLen:%d\n", this, __FUNCTION__, __LINE__, m_pszWrite-m_pszHead, m_pszRead-m_pszHead, m_pszTail-m_pszHead, writeLen);
}