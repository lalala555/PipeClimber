#include "SrodBuffer.h"
#include <memory>
//#include "logger.h"

SrodBuffer::SrodBuffer(void)
    : m_bAlloc(false)
    , m_head(nullptr)
    , m_size(0)
{
    reset();
}

SrodBuffer::~SrodBuffer(void)
{
    free();
}

SrodBuffer::SrodBuffer(char* p_date, unsigned int p_dateLen)
    : m_bAlloc(false)
    , m_head(p_date)
    , m_size(p_dateLen)
{
    reset();
    m_tail = m_head + m_size;
}

SrodBuffer::SrodBuffer(const SrodBuffer& p_obj)
    : m_bAlloc(false)
    , m_head(p_obj.m_head)
    , m_size(p_obj.m_size)
    , m_read(p_obj.m_read)
    , m_write(p_obj.m_write)
    , m_tail(p_obj.m_tail)
{
}

SrodBuffer& SrodBuffer::operator =(const SrodBuffer& p_obj)
{
    if (this == &p_obj)
        return *this;

    m_bAlloc = false;
    m_head = p_obj.m_head;
    m_size = p_obj.m_size;
    m_read = p_obj.m_read;
    m_write = p_obj.m_write;
    m_tail = p_obj.m_tail;

    return *this;
}

char* SrodBuffer::buff()
{
    return m_head;
}

void SrodBuffer::updateWriteOffset(unsigned int p_len)
{
    //     if (m_write >= m_read)
    //         log("rtmp.log", "%s head:%p read:%p tail:%p write:%p len:%6u\n", __FUNCTION__, m_head, m_read, m_tail, m_write, p_len);
    //     else
    //         log("rtmp.log", "%s head:%p write:%p read:%p tail:%p len:%6u\n", __FUNCTION__, m_head, m_write, m_read, m_tail, p_len);

    m_write += p_len;
    if (m_write >= m_read)
        m_tail = m_write;
}

unsigned int SrodBuffer::size() const
{
    return m_size;
}

bool SrodBuffer::alloc(unsigned int p_size)
{
    //已经分配但空间不够
    if (m_bAlloc)
    {
        if (m_size >= p_size)
        {
            reset();
            return true;
        }
        free();
    }

    m_head = new char[p_size];
    if (nullptr == m_head)
        return false;
    m_bAlloc = true;
    m_size = p_size;
    reset();

    return true;
}

bool SrodBuffer::clone(const SrodBuffer& p_obj)
{
    alloc(p_obj.size());
    memcpy(m_head, p_obj.m_head, m_size);

    m_write = m_head + (p_obj.m_write - p_obj.m_head);
    m_read = m_head + (p_obj.m_read - p_obj.m_head);
    m_tail = m_head + (p_obj.m_tail - p_obj.m_head);

    return true;
}

void SrodBuffer::reset()
{
    m_write = m_head;
    m_read = m_head;
    m_tail = m_head;
}

void SrodBuffer::free()
{
    if (m_bAlloc)
    {
        delete[] m_head;
        m_head = nullptr;
        m_bAlloc = false;
    }
    m_size = 0;
    m_read = nullptr;
    m_write = nullptr;
    m_tail = nullptr;
}

bool SrodBuffer::append(const char* p_data, unsigned int p_len)
{
    char* write = writeBuff(p_len);
    if (nullptr == write)
        return false;

    //拷贝数据
    memcpy(write, p_data, p_len);
    updateWriteOffset(p_len);

    return true;
}

bool SrodBuffer::append(const std::vector<std::tuple<const char*, unsigned int>>& p_dataSlips)
{
    unsigned int len = 0;
    for (auto iter : p_dataSlips)
        len += std::get<1>(iter);

    char* write = writeBuff(len);
    if (nullptr == write)
        return false;

    //拷贝数据
    for (auto iter : p_dataSlips)
    {
        memcpy(write, std::get<0>(iter), std::get<1>(iter));
        write += std::get<1>(iter);
    }
    updateWriteOffset(len);

    return true;
}

char* SrodBuffer::writeBuff(unsigned int p_capacity /*= 0*/)
{
    if (m_write < m_read)
    {
        if (m_read - m_write < p_capacity)
            return nullptr;
    }
    else
    {
        char* tail = m_head + m_size;
        if (tail - m_write < p_capacity)
        {
            //尾部空间不足
            if (m_read - m_head < p_capacity)
                return nullptr; //头部空间也不足
            m_write = m_head;
        }
    }
    return m_write;
}

char* SrodBuffer::data()
{
    return m_read < m_tail ? m_read : nullptr;
}

unsigned int SrodBuffer::dataLen()
{
    unsigned int len = m_tail - m_read;
    if (m_write < m_read)
        len += m_write - m_head;
    return len;
}

void SrodBuffer::updateReadOffset(unsigned int p_len)
{
    //     if (m_write >= m_read)
    //         log("rtmp.log", "%s head:%p read:%p tail:%p write:%p len:%6u\n", __FUNCTION__, m_head, m_read, m_tail, m_write, p_len);
    //     else
    //         log("rtmp.log", "%s head:%p write:%p read:%p tail:%p len:%6u\n", __FUNCTION__, m_head, m_write, m_read, m_tail, p_len);

    m_read += p_len;
    if (m_write == m_read)
        m_write = m_head;
    if (m_read == m_tail)
    {
        m_read = m_head;
        m_tail = m_write;
    }
}

