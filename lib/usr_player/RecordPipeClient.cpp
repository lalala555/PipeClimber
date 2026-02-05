#ifdef WIN32
#include "RecordPipeClient.h"
#include "USRError.h"
#include <windows.h>
#include <stdio.h>
#include "UnsOutputDebug.h"
#include "UnsIconv.h"
#include "BaseLogger.h"
#include "TcUnsTime.h"

#define CHAR_SPACE " "
#define SPACE_REPLACE "/*/"
#define MAX_FILE_PATH_LEN 260

RecordPipeClient::RecordPipeClient(void)
{
    m_hPipe = INVALID_HANDLE_VALUE;
}

RecordPipeClient::~RecordPipeClient(void)
{
}

int RecordPipeClient::StartRecordPipeServer(const char* recordFile)
{
    //组装管道名称
    //const char* pszPos = strrchr(recordFile, '\\');
    //sprintf_s(m_szPipeName, "\\\\.\\pipe\\pipeRecord");
    sprintf_s(m_szPipeName, "\\\\.\\pipe\\pipeRecord_%lld", TcUnsTime::GetSeconds());

    //获取执行程序路径
    char szExePath[512] = { 0 };
    GetModuleFileName(NULL, szExePath, 512);

    char* pszTmp = strrchr(szExePath, '\\');
    *(++pszTmp) = '\0';
    strcat_s(szExePath, "pipe_record.exe");

    //组装执行参数
    char szParam[512] = { 0 };
    int nPos = 0;
    nPos = sprintf_s(szParam, "%s ", m_szPipeName); //组装管道名称
    UnsIconv::UTF8ToGB2312(recordFile, szParam + nPos);
    std::string filestr = szParam + nPos;
    SpaceSwitch(filestr, CHAR_SPACE, SPACE_REPLACE);
    memcpy(szParam + nPos, filestr.c_str(), filestr.length());
    szParam[filestr.length() + nPos] = '\0';
    //int nParamLen = strlen(szParam);
    //SHELLEXECUTEINFO  ShExecInfo;
    //memset(&ShExecInfo, 0, sizeof(sizeof(SHELLEXECUTEINFO)));
    m_ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
    m_ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
    //ShExecInfo.fMask = NULL;
    m_ShExecInfo.hwnd = NULL;
    m_ShExecInfo.lpVerb = NULL;
    m_ShExecInfo.lpFile = szExePath;        // 执行的程序名
    m_ShExecInfo.lpParameters = szParam;
    m_ShExecInfo.lpDirectory = NULL;
    m_ShExecInfo.nShow = SW_SHOWNORMAL;                // 全屏显示这个程序
    m_ShExecInfo.nShow = SW_HIDE;
    m_ShExecInfo.hInstApp = NULL;
    if (FALSE == ShellExecuteEx(&m_ShExecInfo))
    {
        DWORD lastError = GetLastError();
        LogFileDebug("record.log", "%s failed, pipe:%s rec:%s err:%u\n", __FUNCTION__, m_szPipeName, recordFile, lastError);
        return USR_ERR_SYS_FINISH;
    }

    LogFileDebug("record.log", "%s success, pipe:%s rec:%s handle=%p\n", __FUNCTION__, m_szPipeName, recordFile, m_ShExecInfo.hProcess);
    return USR_SUCCESS;
}
int RecordPipeClient::StopRecordPipeServer()
{
    //TODO:kill process
    if (m_ShExecInfo.hProcess != NULL)
    {
        TerminateProcess(m_ShExecInfo.hProcess, 0);
        m_ShExecInfo.hProcess = NULL;
    }
    return USR_SUCCESS;
}

int RecordPipeClient::ConnectToRecordPipeServer()
{
    if (WaitNamedPipe(m_szPipeName, 1000) == FALSE)
    {
        LogFileDebug("record.log", "[%p] Wait failed:%d pipe:%s\n", this, GetLastError(), m_szPipeName);
        //cout << "等待命名管道实例失败！" << endl;
        return USR_ERR_NETWORKIO_CONNECT_FAILED;
    }

    m_hPipe = CreateFile(m_szPipeName, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hPipe == INVALID_HANDLE_VALUE)
    {
        //cout << "创建命名管道失败！" << endl;
        LogFileDebug("record.log", "[%p] CreateFile failed:%d\n", this, GetLastError());
        CloseHandle(m_hPipe);
        return USR_ERR_NETWORKIO_BIND_FAILED;
    }
    //cout << "与服务器连接成功！" << endl;
    return USR_SUCCESS;
}
int RecordPipeClient::DisconnectRecordPipeServer()
{
    CloseHandle(m_hPipe);
    //cout << "关闭管道！" << endl;
    return USR_SUCCESS;
}

int RecordPipeClient::SendDataToPipeServer(int dataType, const char* data, int dataLen, int framerate)
{
    PipePacketHead packetHead;
    packetHead.nType = dataType;
    packetHead.nPayloadLen = dataLen;
    packetHead.nFrameRate = framerate;
    int nRet = SendData((const char*)&packetHead, sizeof(PipePacketHead));
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = SendData(data, dataLen);
    if ( USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int RecordPipeClient::SendData(const char* data, int dataLen)
{
    DWORD WriteNum;
    const char* pSendData = data;
    int nDataLen = dataLen;
    while (nDataLen > 0)
    {
        if (WriteFile(m_hPipe, pSendData, nDataLen, &WriteNum, NULL) == FALSE)
        {
            //cout << "数据写入管道失败！" << endl;
            unsOutputDebug("%s %d error:%u\n", __FUNCTION__, __LINE__, GetLastError());
            return USR_ERR_NETWORKIO_SEND_FAILED;
        }
        pSendData += WriteNum;
        nDataLen -= WriteNum;
    }
    return USR_SUCCESS;
}

bool RecordPipeClient::IsProcessRunning()
{
    DWORD exitCode = 0;
    if (FALSE == GetExitCodeProcess(m_ShExecInfo.hProcess, &exitCode))
    {
        DWORD lastError = GetLastError();
        LogFileDebug("record.log", "%s failed, err:%u\n", __FUNCTION__, lastError);
        return false;
    }
    if (STILL_ACTIVE != exitCode)
        return false;

    return true;
}

void RecordPipeClient::SpaceSwitch(std::string &dststr, const char* oldstr, const char* newstr)
{
    int len = strlen(oldstr);
    do
    {
        int nPos = dststr.find_first_of(oldstr);
        if (std::string::npos == nPos)
            break;

        dststr.replace(nPos, len, newstr);
    }
    while (1);
}
#endif