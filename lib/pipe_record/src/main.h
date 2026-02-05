#pragma once
#include <iostream>
#include <string>
#include "QsvCodec.h"

#define SUPPORT_QSV
#define SPACE_REPLACE "/*/"
#define CHAR_SPACE " "
#define MAX_FILE_PATH_LEN 260

#define ENM_CODERC_TYPE_H264     1
#define ENM_CODERC_TYPE_HEVC     2



///////////////////////////////////////////////////////////////////////////////////////////////////////
ushort nConfigRate = 25;
int nSameRatecnt   = 0;
int m_nLastTdiff   = 0;
int nAdapterRate   = 0;
ushort nEncodeType = 1;
bool bQSVflag      = false;


///////////////////////////////////////////////////////////////////////////////////////////////////////
enum PipeDataType
{
    DATA_FRAME = 1,     //AVFrame
    DATA_YUV,           //YUVÊý¾Ý
    DATA_END            //½áÊø
};

typedef struct PipePacketHead
{
    int     nType;
    int     nPayloadLen;
    int     nFrameRate;
} PipePacketHead;
const int  PACKET_HEAD_LEN = sizeof(PipePacketHead);


///////////////////////////////////////////////////////////////////////////////////////////////////////
void SpaceSwitch(std::string &dststr, const char* oldstr, const char* newstr);
int AdaptiveFrameRate(int stampdiff);
int FindFramerate(int diff);