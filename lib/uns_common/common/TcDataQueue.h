#ifndef _TC_DATA_QUEUE_H_
#define _TC_DATA_QUEUE_H_

#include "TcUnsMutex.h"
#include "USRError.h"
#include <memory.h>
#include "UsrCommonConst.h"

enum TeQueueStatus
{
    ENM_QUEUE_STATUS_EMPTY = 0,		//空，没有数据
    ENM_QUEUE_STATUS_READABLE,		//可读的，有数据，且队列没有存满
    ENM_QUEUE_STATUS_FULL			//队列已满
};

//数据队列
template <typename T>
class TcDataQueue
{
public:
    TcDataQueue()
        : pData(NULL)
        , nSize(0)
        , nStatus(ENM_QUEUE_STATUS_EMPTY)
        , nReadPos(0)
        , nWritePos(0)
    {
    }

    virtual ~TcDataQueue()
    {
        if (NULL == pData)
            return ;

        pData = NULL;
    }

    TcDataQueue(T* data, int size)
        : pData(data)
        , nSize(size)
        , nStatus(ENM_QUEUE_STATUS_EMPTY)
        , nReadPos(0)
        , nWritePos(0)
    {
    }

    void SetDataQueue(T* data, int size)
    {
        LOCK_UNSMUTEX(mutex);
        pData = data;
        nSize = size;

        nStatus = ENM_QUEUE_STATUS_EMPTY;
        nReadPos = 0;
        nWritePos = 0;
    }

    void Clear()
    {
        LOCK_UNSMUTEX(mutex);
        nStatus = ENM_QUEUE_STATUS_EMPTY;
        nReadPos = 0;
        nWritePos = 0;
    }

    HANDLE GetHandle()
    {
        return (HANDLE)this;
    }

    int pushData(const T* data)
    {
        if (NULL == data)
            return USR_ERR_SYS_NULL_POINTER;

        LOCK_UNSMUTEX(mutex);

        if (ENM_QUEUE_STATUS_FULL == nStatus)
            return USR_ERR_SYS_QUEUE_FULL;

        T* pWriteData = pData + nWritePos;
        memcpy(pData + nWritePos, data, sizeof(T));

        nWritePos++;
        if (nWritePos >= nSize)
            nWritePos = 0;

        if (nWritePos == nReadPos)
            nStatus = ENM_QUEUE_STATUS_FULL;
        else
            nStatus = ENM_QUEUE_STATUS_READABLE;

        return USR_SUCCESS;
    }

    int PopData(T* data)
    {
        if (NULL == data)
            return USR_ERR_SYS_NULL_POINTER;

        memset (data, 0, sizeof(T));

        LOCK_UNSMUTEX(mutex);

        if (ENM_QUEUE_STATUS_EMPTY == nStatus)
            return USR_ERR_SYS_QUEUE_EMPTY;

        memcpy(data, pData + nReadPos, sizeof(T));

        if (ENM_QUEUE_STATUS_FULL == nStatus)
            nStatus = ENM_QUEUE_STATUS_READABLE;

        nReadPos++;
        if (nReadPos >= nSize)
            nReadPos = 0;

        if (nReadPos == nWritePos)
            nStatus = ENM_QUEUE_STATUS_EMPTY;

        return USR_SUCCESS;
    }
private:
    TcUnsMutex		mutex;			//lock

    T*				pData;			// post message buffer
    int				nSize;			// buffer size

    int				nStatus;

    int				nReadPos;		// positions for reading
    int				nWritePos;		// positions for writing
};

#endif //_TC_DATA_QUEUE_H_
