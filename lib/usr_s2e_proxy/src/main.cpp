#include "S2EProxyServer.h"
#include "USRError.h"
#include <signal.h>
#include <stdio.h>
//#include "xm/netsdk.h"
#include "BaseLogger.h"
#include "UnsMutexChecker.h"
#include "UnsCli.h"
#include "UnsSystemTool.h"
#include "TcUnsTime.h"

bool g_bExit = false;

void normalExit(int sig)
{
    if (SIGPIPE == sig)
    {
        printf("******* ignore SIGPIPE ******\n");
        return;
    }

    g_bExit = true;
    printf("******* normalExit signal:%d ******\n", sig);
    return;
}

void cliQuitHandle(const StringVec& argv)
{
    g_bExit = true;
}

int main(int argc, char* argv[])
{
    int nRet = checkexit("/tmp/usr_s2e_proxy");
    if (nRet != USR_SUCCESS)
    {
        printf("usr_s2e_proxy is running\n");
        return USR_SUCCESS;
    }

    printf("************ argc = %d ****************\n", argc);
    for (int i = 0; i < argc; ++i)
        printf("************ argv[%d] = %s ****************\n", i, argv[i]);

    if (argc >= 2)
    {
        BaseLogger::SetEnableConsole(atoi(argv[1]));
        UnsCli::GetInstance()->Init("uns->", true, 100);
        UnsCli::GetInstance()->AddCmd(UnsCliEntity("q", "input 'quit' to exit program.", cliQuitHandle));
    }

    UnsMutexChecker::GetInstance()->Start();

    S2EProxyServer s2eProxyServer;
    nRet = s2eProxyServer.Init();
    if (USR_SUCCESS != nRet)
    {
        s2eProxyServer.Uninit();
        return nRet;
    }

    if (!s2eProxyServer.Start())
    {
        s2eProxyServer.Stop();
        s2eProxyServer.Uninit();
        return USR_SUCCESS;
    }
    LogInfo("s2eProxyServer start success.\n");

    if (signal(SIGTERM, normalExit) == SIG_ERR
            || signal(SIGPIPE, normalExit) == SIG_ERR)
    {
        s2eProxyServer.Stop();
        s2eProxyServer.Uninit();
        return -1;
    }

    while (1)
    {
        if (g_bExit)
            break;

        sleep(1);
    }

    s2eProxyServer.Stop();
    s2eProxyServer.Uninit();
    UnsMutexChecker::GetInstance()->Stop();

    return 0;
}
