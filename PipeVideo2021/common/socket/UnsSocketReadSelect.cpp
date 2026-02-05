#include "UnsSocketReadSelect.h"
#ifndef WIN32

#include <unistd.h>
#include <memory.h>

UnsSocketReadSelect::UnsSocketReadSelect()
    : m_nMaxSelectSize(DEFAULT_SELECT_SIZE)
{
    nEpoll = epoll_create(m_nMaxSelectSize);
}

UnsSocketReadSelect::~UnsSocketReadSelect()
{
    remove_all();
    if ( -1 != nEpoll)
    {
        close(nEpoll);
        nEpoll = -1;
    }
}

bool UnsSocketReadSelect::addToRead(SOCKETHANDLE hSocket, uint mode, bool isModify)
{
    uint nEvents = EPOLLIN | EPOLLERR | EPOLLRDHUP | EPOLLHUP | mode;
    return add(hSocket, nEvents, isModify);
}
bool UnsSocketReadSelect::addToWrite(SOCKETHANDLE hSocket, uint mode, bool isModify)
{
    uint nEvents = EPOLLOUT | EPOLLERR | EPOLLRDHUP | EPOLLHUP | mode;
    return add(hSocket, nEvents, isModify);
}

bool UnsSocketReadSelect::add(SOCKETHANDLE hSocket, uint events, bool isModify)
{
    if (!isModify && m_socketSet.size() >= m_nMaxSelectSize)
        return false;

    struct epoll_event ev;
    ev.data.fd = hSocket;
    ev.events = events;

    int op = EPOLL_CTL_ADD;
    if (isModify)
        op = EPOLL_CTL_MOD;

    int result = epoll_ctl(nEpoll, op, hSocket, &ev);
    if (0 != result)
        return false;

    if (!isModify)
        m_socketSet.insert(hSocket);

    return true;
}

void UnsSocketReadSelect::remove(SOCKETHANDLE hSocket)
{
    struct epoll_event ev;
    ev.data.fd = hSocket;
    ev.events = 0;
    int result = epoll_ctl(nEpoll, EPOLL_CTL_DEL, hSocket, &ev);

    m_socketSet.erase(hSocket);
}

void UnsSocketReadSelect::remove_all()
{
    SocketSet::iterator iter = m_socketSet.begin();
    for ( ; iter != m_socketSet.end(); ++iter)
    {
        struct epoll_event ev;
        ev.data.fd = *iter;
        ev.events = 0;
        int result = epoll_ctl(nEpoll, EPOLL_CTL_DEL, *iter, &ev);
    }
    m_socketSet.clear();
}

int UnsSocketReadSelect::wait(TsSocketEvent* ptsSet, int size, int p_timeout)
{
    int nSize = DEFAULT_SELECT_SIZE >= size ? size : DEFAULT_SELECT_SIZE;
    int nCount = epoll_wait(nEpoll, arrEvent, DEFAULT_SELECT_SIZE, p_timeout);
    for (int i = 0; i < nCount; ++i)
    {
        if (i >= size)
            break;

        TsSocketEvent* pWritePos = ptsSet + i;
        pWritePos->hSocket = arrEvent[i].data.fd;
        if ( (arrEvent[i].events & EPOLLERR) || (arrEvent[i].events & EPOLLRDHUP) || (arrEvent[i].events & EPOLLHUP) )
            pWritePos->teEvent = ENM_CLOSE;

        else if (arrEvent[i].events & EPOLLIN)
            pWritePos->teEvent = ENM_HAVEDATA;

        else if (arrEvent[i].events & EPOLLOUT)
            pWritePos->teEvent = ENM_WRITEABLE;

        else
            pWritePos->teEvent = ENM_CLOSE;
    }
    return nCount;
}
#endif

