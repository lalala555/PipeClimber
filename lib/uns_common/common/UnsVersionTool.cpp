#include "UnsVersionTool.h"
#include "stdio.h"
#include "string.h"
#include "TcDirTool.h"
#include "UsrDomain.h"

const char* UnsBulidTime(const char* buildDate)
{
    static char buildtime[64] = {0};
    if (strlen(buildtime) > 0)
        return buildtime;

    //__DATE__ 直接输出格式为  Jul 03 2015
    //月份简写：Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec
    int nYear = ((((buildDate [7] - '0') * 10 + (buildDate [8] - '0')) * 10 + (buildDate [9] - '0')) * 10 + (buildDate [10] - '0'));
    int nMonth = 1;
    if ('n' == buildDate[2])
    {
        if ('a' == buildDate[1]) //Jan
            nMonth = 1;
        else                    //Jun
            nMonth = 6;
    }
    else if ('b' == buildDate[2])
        nMonth = 2;

    else if ('r' == buildDate[2])
    {
        if ('a' == buildDate[1]) //Mar
            nMonth = 3;
        else                    //Apr
            nMonth = 4;
    }
    else if ('y' == buildDate[2]) //May
        nMonth = 5;

    else if ('l' == buildDate[2]) //Jul
        nMonth = 7;

    else if ('g' == buildDate[2]) //Aug
        nMonth = 8;

    else if ('p' == buildDate[2]) //Sep
        nMonth = 9;

    else if ('t' == buildDate[2]) //Oct
        nMonth = 10;

    else if ('v' == buildDate[2]) //Nov
        nMonth = 11;

    else if ('c' == buildDate[2]) //Dec
        nMonth = 12;

    int nDay = ((buildDate [4] == ' ' ? 0 : buildDate [4] - '0') * 10 + (buildDate [5] - '0'));

    //efine DATE_AS_INT (((YEAR - 2000) * 12 + MONTH) * 31 + DAY)
    //  sprintf(buildtime, "(%04d/%02d/%02d)%s", nYear, nMonth, nDay, __TIME__);
    sprintf(buildtime, "(%04d/%02d/%02d)", nYear, nMonth, nDay);
    return buildtime;
}

void GetVersion(const int type, const char* dvsVersion, char* version, const char* buildTime)
{
    char dvsTpye;
    if (NULL == dvsVersion || NULL == version)
        return ;
    switch (type)
    {
    case ENM_DVS_ROBOT:
        dvsTpye = 'R';
        break;
    case ENM_DVS_CLIENT:
        dvsTpye = 'C';
        break;
    case ENM_DVS_SERVER:
        dvsTpye = 'S';
        break;
    case ENM_DVS_SDK:
        dvsTpye = 'I';
        break;

    default:
        break;
    }
    sprintf(version, "V%s%c%s%s", PROTOCOL_VERSIONS, dvsTpye, dvsVersion, UnsBulidTime(buildTime));
}

void RecodeVersion(const char* logPath, int dvsType, const char* dvsVersion, const char* buildTime)
{
    static bool isRecode = false;

    if (isRecode)
        return ;
    isRecode = true;

    char version[MAX_VERSION_LEN] = {0};
    const char* logdir;

    if (NULL == dvsVersion)
        return;

    GetVersion(dvsType, dvsVersion, version, buildTime);
    if (NULL == logPath || logPath == "")
        logdir = "./log/version.log";
    else
        logdir = logPath;
    const char* pcBeg = logdir;
    const char* pcLastDir = strrchr(logdir, '/');
    char szPath[256] = { 0 };
    memcpy(szPath, logPath, pcLastDir - pcBeg);
    bool bdir = TcDirTool::IsDirExist(szPath);

    if (!bdir)
    {
        TcDirTool::CreateDir(szPath);
        //LogInfo("Cread dir:%s\n", logdir);
    }

    FILE* pf = fopen(logdir, "wb");
    if (NULL == pf)
        return;
    int len = strlen(version);
    fwrite(version, 1, len, pf);
    fclose(pf);
}

