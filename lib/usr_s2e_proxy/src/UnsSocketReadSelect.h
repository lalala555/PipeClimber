#ifndef  _UNS_SOCKET_READ_SELECT_H_
#define  _UNS_SOCKET_READ_SELECT_H_

#include <sys/epoll.h>
#include "SocketConst.h"
#include <set>

#define DEFAULT_SELECT_SIZE  256

/************************************************************************
TcSocketReadSelect实现socket read异步事件监听。
1、最多可监听256个socket。
2、使用该类时，只需加入要监听的socket，然后调用wait函数，可获得有事件的
socket个数，然后调用check可依次检查各socket的事件进行处理。

注意：
1、将一个socket关闭前必须首先从调用该类的remove函数从监听列表中删除
2、该类非线程安全，add，remove，wait，check函数不能被多线程同时访问
************************************************************************/
enum TeSocketEvent
{
    ENM_NODATA = 0,
    ENM_CLOSE = 1,
    ENM_HAVEDATA = 2,
    ENM_WRITEABLE = 3
};

typedef struct TsSocketEventSet
{
    SOCKETHANDLE	hSocket;
    TeSocketEvent	teEvent;
} TsSocketEventSet;

typedef std::set<SOCKETHANDLE> SocketSet;

class UnsSocketReadSelect
{
public:
    UnsSocketReadSelect();
    ~UnsSocketReadSelect();

    /************************************************************************
    添加一个要监听的socket
    ************************************************************************/
    bool addToRead(SOCKETHANDLE hSocket, uint mode = !EPOLLET, bool isModify = false);
    bool addToWrite(SOCKETHANDLE hSocket, uint mode = !EPOLLET, bool isModify = false);

    /************************************************************************
    删除一个正监听的socket
    ************************************************************************/
    void remove(SOCKETHANDLE hSocket);
    void remove_all();

    /************************************************************************
    等待socket事件
    输入参数：p_timeout  超时，单位是毫秒
    输出参数：ptsSet, socket及相应的对应的事件
    返回值：0　超时；不然是有事件的socket个数
    ************************************************************************/
    int wait(TsSocketEventSet* ptsSet, int size, int p_timeout);

private:
    bool add(SOCKETHANDLE hSocket, uint events, bool isModify);

private:
    int						nEpoll;

    uint                    m_nMaxSelectSize;
    SocketSet               m_socketSet;

    struct epoll_event		arrEvent[DEFAULT_SELECT_SIZE];
};

#endif //_UNS_SOCKET_READ_SELECT_H_
