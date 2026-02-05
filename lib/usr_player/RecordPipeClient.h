#ifndef _RECORD_PIPE_CLIENT_H_
#define _RECORD_PIPE_CLIENT_H_

#ifdef WIN32
#include <windows.h>
#include <iostream>
#include <string>

class RecordPipeClient
{
public:
    enum PipeDataType
    {
        DATA_FRAME = 1,     //AVFrame
        DATA_YUV,           //YUV数据
        DATA_END            //结束
    };
    RecordPipeClient(void);
    virtual ~RecordPipeClient(void);

    int StartRecordPipeServer(const char* recordFile);
    int StopRecordPipeServer();
    bool IsProcessRunning();

    int ConnectToRecordPipeServer();
    int DisconnectRecordPipeServer();

    int SendDataToPipeServer(int dataType, const char* data, int dataLen, int framerate);

private:
    int SendData(const char* data, int dataLen);
    void SpaceSwitch(std::string &dststr, const char* oldstr, const char* newstr);

private:
    RecordPipeClient(const RecordPipeClient& p_objRecordPipeClient);
    RecordPipeClient& operator=(const RecordPipeClient& p_objRecordPipeClient);

    typedef struct PipePacketHead
    {
        int     nType;
        int     nPayloadLen;
        int     nFrameRate;
    } PipePacketHead;

private:
    char            m_szPipeName[128];//管道名称
    void*           m_hPipe;          //管道句柄

    SHELLEXECUTEINFO  m_ShExecInfo;
};
#endif // WIN32

#endif //_RECORD_PIPE_CLIENT_H_