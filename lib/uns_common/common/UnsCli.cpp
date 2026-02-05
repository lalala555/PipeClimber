#include "UnsCli.h"
#ifndef WIN32
#include "USRError.h"
#include "TcUnsTime.h"
#include <unistd.h>
#include "TcUnsSocket.h"
#include <stdio.h>
#include "UnsOutputDebug.h"

UnsCliEntity::UnsCliEntity(const char* cmd, const char* help, funcCliHandle handle)
    : m_strCmd(cmd)
    , m_strHelp(help)
    , m_funcCliHandle(handle)
{
}
UnsCliEntity::~UnsCliEntity()
{
}
UnsCliEntity::UnsCliEntity(const UnsCliEntity& cliEntity)
    : m_strCmd(cliEntity.m_strCmd)
    , m_strHelp(cliEntity.m_strHelp)
    , m_funcCliHandle(cliEntity.m_funcCliHandle)
{
}
UnsCliEntity& UnsCliEntity::operator=(const UnsCliEntity& cliEntity)
{
    if (this == &cliEntity)
        return *this;

    m_strCmd = cliEntity.m_strCmd;
    m_strHelp = cliEntity.m_strHelp;
    m_funcCliHandle = cliEntity.m_funcCliHandle;
    return *this;
}

std::string UnsCliEntity::GetCmd()const
{
    return m_strCmd;
}
std::string UnsCliEntity::GetHelp()const
{
    return m_strHelp;
}
void UnsCliEntity::runCmd(const StringVec& argv)
{
    if (NULL == m_funcCliHandle)
        return ;
    m_funcCliHandle(argv);
}




void cliHelpHandle(const StringVec& argv)
{
    UnsCli::GetInstance()->OutputHelp();
}

UnsCli* UnsCli::GetInstance()
{
    static UnsCli cli;
    return &cli;
}

UnsCli::UnsCli(void)
    : TcUnsThread("UnsCli")
{
    Init("->", false, 100);
}

UnsCli::~UnsCli(void)
{
}

void UnsCli::Init(const char* prefix, bool enable, int timeoutMsc)
{
    m_bEnable = enable;
    m_nTimeoutMsc = timeoutMsc;
    if (NULL == prefix)
        return ;

    AddCmd(UnsCliEntity("h", "output cmd help info.", cliHelpHandle));

    strcpy(m_szPrefix, prefix);
    m_nPrefixLen = strlen(m_szPrefix);
    write(1, m_szPrefix, m_nPrefixLen);

    if (enable)
        TcUnsThread::Start();
}

char UnsCli::AddCmd(const UnsCliEntity& cliEntity)
{
    UnsCliEntityMap::iterator iter = m_cliEntityMap.find(cliEntity.GetCmd());
    if (m_cliEntityMap.end() != iter)
    {
        unsOutputDebug("UnsCli::AddCmd %s failed, cmd existed.\n%s\n", cliEntity.GetCmd().c_str(), iter->second.GetHelp().c_str());
        return 0;
    }
    m_cliEntityMap.insert(std::make_pair(cliEntity.GetCmd(), cliEntity));
    return 0;
}

void UnsCli::OutputHelp()
{
    UnsCliEntityMap::iterator iter = m_cliEntityMap.begin();
    for ( ; iter != m_cliEntityMap.end(); ++iter)
        unsOutputDebugNTime("%-10s %s\n", iter->first.c_str(), iter->second.GetHelp().c_str());
}

int UnsCli::Thread()
{
    if (!m_bEnable)
        return USR_ERR_THREAD_STOP;

    Handle(m_nTimeoutMsc);
    return USR_SUCCESS;
}

int UnsCli::Handle(int timeoutMsc)
{
    fd_set rset;
    FD_ZERO(&rset);
    int fd = fileno(stdin);
    FD_SET(fd, &rset);

    struct timeval objTimeOut;
    struct timeval* pTimeOut = NULL;
    if (timeoutMsc >= 0)
    {
        objTimeOut.tv_sec = timeoutMsc / 1000;
        objTimeOut.tv_usec = (timeoutMsc % 1000) * 1000;
        pTimeOut = &objTimeOut;
    }

    int nRet = ::select(fd + 1, &rset, NULL, NULL, pTimeOut);
    if (0 == nRet)
        return USR_SUCCESS;
    else if (0 > nRet)
    {
        printf("Accept select\n");
        return USR_SUCCESS;
    }

    // fp 描述符上是否有可读事件发生(即用户输入了数据)
    if (!FD_ISSET(fd, &rset))
        return USR_SUCCESS;

    char szCmdBuff[128] = {0};
    int cmdLen = read(0, szCmdBuff, sizeof(szCmdBuff));
    cmdLen -= 1;
    szCmdBuff[cmdLen] = 0;

    //for (int i = 0; i < cmdLen; ++i)
    //{
    //    printf("%02x ", (uchar)szCmdBuff[i]);
    //}
    //printf("\ncmd:%s %d ret:%d\n", szCmdBuff, cmdLen, nRet);

    HandleCli(szCmdBuff, cmdLen);

    write(1, m_szPrefix, m_nPrefixLen);

    return USR_SUCCESS;
}

int UnsCli::HandleCli(char* cmdBuff, int cmdLen)
{
    if (0 == cmdLen)
        return USR_SUCCESS;

    if (cmdBuff[0] == '\n')
        return USR_SUCCESS;

    const char CMD_SEPARATOR[2] = " ";
    char* tmp;

    std::string strCmd;
    StringVec strParamVec;

    ///* 获取第一个子字符串 */
    char* cmd = strtok_s(cmdBuff, CMD_SEPARATOR, &tmp);
    strCmd = cmd;

    ///* 继续获取其他的子字符串 */

    cmd = strtok_s(NULL, CMD_SEPARATOR, &tmp);
    while ( cmd != NULL )
    {
        strParamVec.push_back(cmd);
        cmd = strtok_s(NULL, CMD_SEPARATOR, &tmp);
    }

    UnsCliEntityMap::iterator iter = m_cliEntityMap.find(strCmd);
    if (m_cliEntityMap.end() == iter)
    {
        unsOutputDebug("Unknown Cmd:%s\n", strCmd.c_str());
        return USR_SUCCESS;
    }
    iter->second.runCmd(strParamVec);

    return USR_SUCCESS;
}

#endif