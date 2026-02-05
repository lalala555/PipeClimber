#ifndef _SRODCOMMON_H_
#define _SRODCOMMON_H_


/**********************************************************************/
//此处用于控制文件编译字节对齐，拷贝时两行注释间内容需一起拷贝，
//结束处的“恢复默认对齐状态”部分也要一起拷贝，否则win32下pragma pack入栈出栈不匹配
#ifndef WIN32
    #ifndef _PACKED_1_
        #define _PACKED_1_ __attribute__((packed, aligned(1)))    // for gcc
    #endif
#else
    #pragma pack(push, 1)

    #ifndef _PACKED_1_
        #define _PACKED_1_
    #endif
#endif

typedef void(__stdcall* CallbackConnected)(int errCode, void* dwUser);
typedef void(__stdcall* CallbackFrame)(void* frame, void* dwUser);
typedef int(__stdcall* CallbackDataCapture)(void* dst, int size, void* dwUser);
typedef void(__stdcall* CallbackRemovesignal)(int p_video, int p_audio, void* dwUser);

/**********************************************************************/
/***** 流数据类型 *****/
enum StreamType
{
    STREAM_UNKNOWN = 0,    //未知类型
    STREAM_VIDEO   = 1,    //视频流
    STREAM_AUDIO   = 2     //音频流
};

/***** 流编码类型 *****/
enum EncodingType
{
    ENCODING_UNKNOWN = 0,    //未知类型
    ENCODING_H264    = 1,    //视频H264编码
    ENCODING_H265    = 2,    //视频H265编码
    ENCODING_YV12    = 3,    //视频YV12数据
    ENCODING_MJPEG   = 4,    //HTTP视频流
    ENCODING_G711    = 10    //音频G711编码
};

/***** 帧类型 *****/
enum FrameType
{
    FRAME_UNKNOWN = 0,    //未知类型
    FRAME_I       = 1,    //I帧
    FRAME_P       = 2     //P帧
};

/***** 视频数据头 *****/
typedef struct FrameHead
{
    char           _dvsID[8];      //设备ID
    int            _channelID;     //视频通道号
    int            _streamID;      //流编号
    int            _streamType;    //流类型，TeStreamType
    int            _encodingType;  //编码格式,TeEncoderType
    int            _sequenceId;    //数据帧序号
    int            _frameType;     //数据帧类型,TeFrameType
    int            _frameRate;     //帧率
    int            _imageWidth;    //视频宽度
    int            _imageHeight;   //视频高度
    long long      _timestamp;     //数据采集时间戳，单位为毫秒
    unsigned int   _frameLen;      //数据有效长度
} _PACKED_1_ FrameHead;

/***** 视频帧 *****/
typedef struct SrodFrame
{
    FrameHead    _head;
    char*        _frame;           //数据
} _PACKED_1_ SrodFrame;

/**********************************************************************/
//恢复默认对齐状态
#ifdef WIN32
    #pragma pack(pop)
#endif
/**********************************************************************/

#endif //_SRODCOMMON_H_