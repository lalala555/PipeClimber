#ifndef SCT_DATATYPE_H
#define SCT_DATATYPE_H

#include "stdio.h"


////////////////////////
//#define WINDOWS_SDK (1)

//////////////////////
#define print(x) (printf(x)) 
////////////////////////
#if WINDOWS_SDK

#else
#define INVALID_SOCKET (-1)
#endif

typedef unsigned char  		U8;
typedef	char  				S8;
typedef unsigned short int	U16;
typedef signed   short int	S16;
typedef unsigned int  		U32;
typedef signed int    		S32;

typedef void* HChannel; 

struct FrameInfo
{
	char* _pData;
	int len;
	int width;
	int height;
};

struct FrameInfoFt
{
	float* _pData;
	int len;
	int width;
	int height;
};

struct MemData{
	char* pData;
	int len;
};


//广播信息
typedef struct TagBroadcastInfo{
	char szDevName[32];			//设备名称
	char szConnectStatus[8];	//链接状态
	char szSysVersion[16];		//系统版本
	char szBuildTime[32];		//编译时间
	U8 ipAddr[4];				//IP地址
	U8 netMask[4];				//子网掩码
	U8 gateway[4];				//默认网关
	U8 macAddress[6];			//mac地址
	U16 tcpServerPort;			//TCP服务端口
	U16 u16Dhcp;				//DHCP
	U16 u16DevType;				//设备类型
	U16 u16udpRawDataPort;	    //原始数据本地接收端口（非测温型）
	U32 u32BaudSpeed;		    //not used
	U16 u16OnvifPort;			//onvif port
	U16 u16RtspPort;		    //rtsp port
	U8  reserved[12];			//not used
}BROADCAST_INFO;

#if WINDOWS_SDK
typedef void (__stdcall   *FunLogPrint)(HChannel hChannel, char* ipV4 ,char* pRunState);
typedef void (__stdcall   *FunBroadcastInfo)(BROADCAST_INFO* pBroadcastInfo);
typedef void (__stdcall   *FunGetRaw)(HChannel hChannel,char* pRawShort, int totalLen,int width, int height);
typedef void (__stdcall   *FunGetGray)(HChannel hChannel,char* pGray, int totalLen,int width, int height);
typedef void (__stdcall   *FunGetRGB)(HChannel hChannel,char* pRGB, int totalLen,int width, int height);
typedef void (__stdcall   *FunGetJpg)(HChannel hChannel,char* pJpg, int nJpgLen);
typedef void (__stdcall   *FunGetPztMarker)(HChannel hChannel,char* pJson, int nJsonLen);
typedef void (__stdcall   *FunMtParaDataChanged)(HChannel hChannel,char* pMtPara, int len);
typedef void (__stdcall   *FunGetDeviceSerialData)(HChannel hChannel,char* pSerialData, int len, int serialType);
#else

typedef void (  *FunLogPrint)(HChannel hChannel, char* ipV4 , char* pRunState);
typedef void (  *FunBroadcastInfo)(BROADCAST_INFO* pBroadcastInfo);
typedef void (  *FunGetRaw)(HChannel hChannel,char* pRawShort, int totalLen,int width, int height);
typedef void (  *FunGetGray)(HChannel hChannel,char* pGray, int totalLen,int width, int height);
typedef void (  *FunGetRGB)(HChannel hChannel,char* pRGB, int totalLen,int width, int height);
typedef void (  *FunGetJpg)(HChannel hChannel,char* pJpg, int nJpgLen);
typedef void (  *FunGetPztMarker)(HChannel hChannel,char* pJson, int nJsonLen);
typedef void (  *FunMtParaDataChanged)(HChannel hChannel,char* pMtPara, int len);
typedef void (  *FunGetDeviceSerialData)(HChannel hChannel,char* pSerialData, int len, int serialType);
#endif

/*Json File Example (No order):  Tour Marker  
{"bxs":[{"no":0,"x0":217,"x1":314,"y0":57,"y1":150}],"lis":[{"no":0,"x0":105,"x1":181,"y0":77,"y1":176}],"preset":4,"pts":[{"no":0,"x":180,"y":65},{"no":1,"x":89,"y":170},{"no":2,"x":306,"y":187}]}
*/


enum JPEG_SIZE
{
	JPEG_SIZE_INVALID = -1,
	JPEG_SIZE_720x576,
	JPEG_SIZE_640x480,
	JPEG_SIZE_352x288,
	JPEG_SIZE_320x240,
};

typedef struct
{
	U16 u16X;					//水平方向坐标
	U16 u16Y;					//垂直方向坐标
}ZS_POINT;

typedef enum
{
	VIRTUAL_KEY_MENU = 0,
	VIRTUAL_KEY_LEFT,
	VIRTUAL_KEY_RIGHT,
	VIRTUAL_KEY_UP,
	VIRTUAL_KEY_DOWN,
	VIRTUAL_KEY_MENU_LONG,
	VIRTUAL_KEY_LEFT_LONG,
	VIRTUAL_KEY_RIGHT_LONG,
	VIRTUAL_KEY_UP_LONG,
	VIRTUAL_KEY_DOWN_LONG,

	VIRTUAL_KEY_STOP, //20180419
}VIRTUAL_KEYBOARD;


typedef struct TagCapabilitySet{
	char _bOpen;			//1:开启 0:关闭
	char _bOverTcp;			//1:TCP  0:UDP
	char _nIniFPS;			//初始帧率
	char res[5];			//保留字节
}CapabilitySet;

typedef struct TagOpenParams{
	char _ipV4[16];				//设备IP地址,	如192.168.1.128
	int _destPort;				//设备服务端口，默认4321
	int _iniFps;				//Waring: Obsolete(已经停止使用)
	int _encodeJpg;				//有效: 仅仅在V3.2以下；  是否开启JPG传输， 0:不开启	1:开启
	JPEG_SIZE _jpgSize;			//Waring: Obsolete(已经停止使用)；  JPG帧率枚举值
	int _bAutoReconnect;		//当超过心跳超时时间，是否开启自动重链    0:不开启	1:开启
	int _heartBreakTimeOut;		//心跳超时时间,单位秒；  到达超时时间后， 如果不设置自动重连，则退出exe
	int _rtsp2Jpg;				//Waring: Obsolete(已经停止使用)；0:不开启	1:开启
	char _userName[16];			//Waring: Obsolete(已经停止使用)；用户名 admin   (USE_OPENCV == 1)
	char _passWord[16];			//Waring: Obsolete(已经停止使用)；密码	 12345   (USE_OPENCV == 1)
	int _rtspPort;				//Waring: Obsolete(已经停止使用)；端口	 554     (USE_OPENCV == 1)
	int _rgbStream;				//Waring: Obsolete(已经停止使用)；1:rgb 0:bgr    (red green blue)
	////////////////////////////
	int _bCapabilitySet;		//启用能力集;	1:启用  0:停止启用
	CapabilitySet _tempStream;  //温度流配置;
	CapabilitySet _rawStream;   //原始帧流配置;
	CapabilitySet _jpgStream;   //JPG流配置;
	char res[144];				//保留
}OpenParams;

enum ColorRule
{
	IMG_COLORRULE_BLACK_HOT = 0,    //黑热色标
	IMG_COLORRULE_WHITE_HOT,        //白热色标
	IMG_COLORRULE_IRON,				//铁红
	IMG_COLORRULE_RAINBOW,			//彩虹
	IMG_COLORRULE_LAVA,				//熔岩
	IMG_COLORRULE_RAINBOW_ENHANCE,	//彩虹增强
	IMG_COLORRULE_MOLTEN_METAL,		//熔融金属
	IMG_COLORRULE_BLUE_RED,			//蓝红
	IMG_COLORRULE_AMBER,			//琥珀
};

typedef ColorRule COLORRULE_TYPE;


typedef struct TagMtImgInfo{
	int			version;			//结构体版本

	//////////////////////////////////
	float		ftMaxTemper;		//图像最高温度
	float		ftMinTemper;		//图像最低温度
	float		ftAvgTemper;		//图像平均温度
	S16			s16MaxGray;			//图像最大灰度
	S16			s16MinGray;			//图像最小灰度
	S16			s16AvgGray;			//图像平均灰度

	float 		ftEmissivity;		//比辐射率
	float 		ftAmbientTemper;	//环温温度
	float 		ftBKTemper;			//目标背景温度
	U32 		u32ObjDistX10;		//测温目标距离*10，单位为分米
	float		ftReviseTemper;		//修正温度
	U8			u8Hum;				//湿度 1-100之间
	float		ftTransCoff;		//透过率

	COLORRULE_TYPE enColorRule;		//色标索引值
	U8			u8StallNo;			//当前档位
	U8			u8StallNum;			//档位数量
	float 		ftStallMaxTemper;	//当前档位测温最大温度值
	float 		ftStallMinTemper;	//当前档位测温最小温度值
	
	//////////////////////////////////
	float		ftAStallMinTemp;	//低温档下限温度	Calibration-Index: 0
	float		ftAStallMaxTemp;	//低温档上限温度	Calibration-Index: 0
	float		ftBStallMinTemp;	//高温档下限温度	Calibration-Index: 1
	float		ftBStallMAxTemp;	//高温档上限温度	Calibration-Index: 1
	ZS_POINT 	stMaxPt;			//图像最高温度像素点的坐标
	ZS_POINT 	stMinPt;			//图像最低温度像素点的坐标
	float		ftCameraTemper;		//相机温度
	U32			nSerialNumber;		//相机序列号
}MtImgInfo;




typedef enum
{
	ALARM_STATUS_BIT					= 0,	//目标是否报警
	ALARM_HIGHER_TEMPER_STATUS_BIT		= 1,	//高温报警
	ALARM_LOWER_TEMPER_STATUS_BIT		= 2,	//低温报警
	ALARM_GLOBAL_STATUS_BIT				= 3,	//全局是否有报警
	ALARM_HIGH_SHOW_BIT					= 4,	//测温对象高温是否显示
	ALARM_LOW_SHOW_BIT					= 5,	//测温对象低温是否显示
	ALARM_FLASH_BIT						= 6,	//如果报警了，测温对象是否闪烁标志位
	ALARM_HIGH_FLASH_BIT					= 4,	//如果报警了,高温是否闪烁
	ALARM_LOW_FLASH__BIT					= 5,	//如果报警了,低温是否闪烁
	ALARM_FLAG_END
}ALARM_FLAG;//0~31

#define	MT_ALARM_FLAG_STATUS_TARGET		(1u<<ALARM_STATUS_BIT)
#define	MT_ALARM_FLAG_STATUS_HIGH		(1u<<ALARM_HIGHER_TEMPER_STATUS_BIT)
#define	MT_ALARM_FLAG_STATUS_LOW		(1u<<ALARM_LOWER_TEMPER_STATUS_BIT)
#define	MT_ALARM_FLAG_STATUS_GLOBAL		(1u<<ALARM_GLOBAL_STATUS_BIT)
#define	MT_ALARM_FLAG_STATUS_HIGH_SHOW	(1u<<ALARM_HIGH_SHOW_BIT)
#define	MT_ALARM_FLAG_STATUS_LOW_SHOW	(1u<<ALARM_LOW_SHOW_BIT)
#define	MT_ALARM_FLAG_STATUS_FLASH		(1u<<ALARM_FLASH_BIT)
#define	MT_ALARM_FLAG_STATUS_HIGH_FLASH		(1u<<ALARM_HIGH_FLASH_BIT)
#define	MT_ALARM_FLAG_STATUS_LOW_FLASH		(1u<<ALARM_LOW_FLASH__BIT)



typedef enum
{
	ALARM_TYPE_HIGHER = 0,
	ALARM_TYPE_LOWER,
	ALARM_TYPE_INTER,
	ALARM_TYPE_OUTER,
	ALARM_TYPE_END
}ALARM_TYPE;			//报警模式

typedef struct
{
	ALARM_TYPE 		enAlarmType;			//报警的类型 超温报警 低温报警 区间报警 两头报警
	U32			 	u32AlarmlFlag;			//ALARM_FLAG,报警标志位
	float			ftHighTemper;			//超温报警时的报警温度 低温报警时无效 区间报警跟两头报警时的温度上限
	float			ftLowTemper;			//低温报警时的报警温度 高温报警时无效  区间报警跟两头报警时的温度下限
	U8				u8AlarmIoOutSwitch;		//是否打开io通断报警
	U8				u8Reserve[7];			//
}ALARM_INFO;

typedef struct
{
	U32 					u32CtrlFlag;			//控制标志位,MTAPP_OBJ_CONTROL_FLAG
	ZS_POINT 				stPt;					//点坐标
	U16 					u16EmissX1000;			//比辐射率x1000
	S16 					s16Gray;				//该点灰度值
	U32 					u32ObjDistX10;			//测温目标距离*10，单位为分米，例如1米距离，u32DistantX10=10;
	float 					ftTemper;				//该点温度值
	float 					ftBKTemper;				//目标背景温度
	float					ftReviseTemper;			//修正温度
	ALARM_INFO 				stAlarmType;			//报警信息
	U8						u8Reserve[8];			//保留

}MT_POINT;


typedef struct
{
	U32 					u32CtrlFlag;		//控制标志位,MTAPP_OBJ_CONTROL_FLAG
	ZS_POINT 				stStartPt;			//线段的起始端点
	ZS_POINT 				stEndPt;			//线段的结束端点
	U16 					u16EmissX1000;		//比辐射率x1000
	S16 					s16AvgGray;			//线段灰度平均值
	S16 					s16MinGray;			//线段灰度最小值
	S16 					s16MaxGray;			//线段灰度最大值
	U32 					u32ObjDistX10;		//测温目标距离*10，单位为分米，例如1米距离，u32DistantX10=10;
	float 					ftAvgTemper;		//线段区域平均温度
	float 					ftMinTemper;		//线段区域最低温度
	float 					ftMaxTemper;		//线段区域最高温度
	float 					ftBKTemper;			//目标背景温度
	float					ftReviseTemper;		//修正温度
	ZS_POINT 				stMaxPt;			//线段灰度最大值像素点的坐标
	ZS_POINT 				stMinPt;			//线段灰度最小值像素点的坐标
	ALARM_INFO 				stAlarmType;		//报警信息
	U8						u8Reserve[8];		//保留
}MT_LINE;

typedef struct
{
	U32 					u32CtrlFlag;			//控制标志位,MTAPP_OBJ_CONTROL_FLAG
	ZS_POINT 				stTopLeft;			//矩形左上点坐标
	ZS_POINT 				stDownRight;		//矩形右下点坐标
	U16 					u16EmissX1000;			//比辐射率x1000
	S16 					s16AvgGray;				//矩形区域灰度平均值
	S16 					s16MinGray;				//矩形区域灰度最小值
	S16 					s16MaxGray;				//矩形区域灰度最大值
	U32 					u32ObjDistX10;			//测温目标距离*10，单位为分米，例如1米距离，u32DistantX10=10;
	float 					ftAvgTemper;			//矩形区域平均温度
	float 					ftMinTemper;			//矩形区域最低温度
	float 					ftMaxTemper;			//矩形区域最高温度
	float 					ftBKTemper;				//目标背景温度
	float					ftReviseTemper;			//修正温度
	ZS_POINT 				stMaxPt;			//矩形区域灰度最大值像素点的坐标
	ZS_POINT 				stMinPt;			//矩形区域灰度最小值像素点的坐标
	ALARM_INFO 				stAlarmType;			//报警信息
	U8						u8Reserve[8];			//保留
}MT_RECT;


typedef struct TagPointInfo
{
	int					index;					//0 1 2..
	MT_POINT			mtPoint;
}PointInfo;

typedef struct TagLineInfo
{
	int					index;					//0 1 2..
	MT_LINE				mtLine;
}LineInfo;

typedef struct TagRectInfo
{
	int					index;					//0 1 2..
	MT_RECT				mtRect;
}RectInfo;

typedef struct TagPointPosition{
	int					index;					//0 1 2..
	ZS_POINT			zsPoint;
	int					enable;
}PointPosition;

typedef struct TagLinePosition{
	int					index;					//0 1 2..
	ZS_POINT			stStartPt;
	ZS_POINT			stEndPt;
	int					enable;
}LinePosition;

typedef struct TagRectPosition{
	int					index;					//0 1 2..
	ZS_POINT			stTopLeft;
	ZS_POINT			stBottomRight;
	int					enable;
}RectPosition;

//测温标记类型
enum ObjType{
	ObjTypePoint,		//点
	ObjTypeLine,		//线
	ObjTypeRect,		//矩形
	ObjTypeImg,			//图像
};

//测温标记属性
typedef struct TagObjAttributes{
	ObjType objType;		//目标类型 ，点，线，矩形
	int		index;			//索引
	float	ftEmissivity;	//辐射率
	float	ftBKTemper;		//摄氏度
	float	ftDistance;		//单位m
}ObjAttributes;

//测温常用属性
typedef struct TagMtAttributes{
	float	ftEmissivity;		//辐射率  0.0～1.0
	float	ftBKTemper;			//背景温度	摄氏度 
	float	ftDistance;			//距离	单位m	
}MtAttributes;

//串口数据结构体
typedef struct TagSerialPortData{
	char* data;
	int   dataLen;   //<= 250 Bytes
}SerialPortData;

//报警信息结构体
typedef struct TagAlarmInfo{
	ObjType		objType;		//目标类型 ,点,线,矩形, 全局
	int			index;			//标记索引 ,点,线,矩形
	ALARM_TYPE 	enAlarmType;	//报警的类型 超温报警 低温报警 区间报警 两头报警
	float		ftHighTemper;	//超温报警时的报警温度 低温报警时无效 区间报警跟两头报警时的温度上限
	float		ftLowTemper;	//低温报警时的报警温度 高温报警时无效  区间报警跟两头报警时的温度下限
	int			alarmStatus;	//报警状态  1:发生报警  0:未发生报警
}AlarmInfo;


//////////////////////////////智能分析相关结构体
#define MAX_EVENT_AREA (5)

enum EventType{
	Event_CrossLineAlarm = 0,
	Event_MotionDetection,
	Event_AreaInvasion,
};
typedef struct _MD_POINT
{
	S16 s16X;
	S16 s16Y;
}MD_POINT;
typedef struct TagEventArea{
	char direction;     // 0: 1: ； A-B A->B B->A
	char enable;        // 开关 0关 1开
	char sensitivity;   // 灵敏度 0~100
	char reserve;       //
	int reserve2;		//
	int ptCount;        //
	MD_POINT pt[6];		//
}EventArea;
typedef struct TagEventConfig{
	char eventType;      //  0移动侦测 1区域入侵 2跨线报警
	char enable;         //  开关 0关 1开
	char show;           //  显示 0隐藏 1显示
	char reserve;
	int reserve2;
	int nAreaCount;
	EventArea szEventArea[MAX_EVENT_AREA];
}EventConfig;

typedef struct
{
	U32 u32ID;									//报警识别码  0xABCD1000
	U8 u8MoveLine[MAX_EVENT_AREA];
	U8 u8MovDetect[MAX_EVENT_AREA];
	U8 u8MoveIntrude[MAX_EVENT_AREA];
	U8 u8Reseve[MAX_EVENT_AREA];
}GUI_MD_ALARM_BCK;

typedef struct
{
	U32 u32ID;									//坐标识别码  0xABCD1001
	EventConfig stEventMoveD;                   //移动侦测   事件
	EventConfig stEventIntrudeD;				//入侵事件
	EventConfig stEventLineD;					//拌线事件
}GUI_MD_AREA_BCK;


typedef struct TagEventResult{

	//越界报警
	unsigned short IA_LINE_0:1;			//0:No Alarm ; 1:Alarm
	unsigned short IA_LINE_1:1;
	unsigned short IA_LINE_2:1;
	unsigned short IA_LINE_3:1;
	unsigned short IA_LINE_4:1;
	unsigned short IA_reserved:1;

	//移动侦测
	unsigned short IA_MD_0:1;		//0:No Alarm ; 1:Alarm
	unsigned short IA_MD_1:1;
	unsigned short IA_MD_2:1;
	unsigned short IA_MD_3:1;
	unsigned short IA_MD_4:1;

	//入侵
	unsigned short IA_MD_INVADE_0:1;	//0:No Alarm ; 1:Alarm
	unsigned short IA_MD_INVADE_1:1;
	unsigned short IA_MD_INVADE_2:1;
	unsigned short IA_MD_INVADE_3:1;
	unsigned short IA_MD_INVADE_4:1;

	unsigned short reserved;

}EventResult;

enum StreamType{
	StreamType_Main = 0,
	StreamType_Sub,
};

typedef struct TagVideoSettings{
	StreamType streamType;
	int nEncodePerformance;		// 0 - base,	1 - middle,		2 - high
	int nFrameRate;				//For example: 25 fps
	int nBitrateType;			// 0 -Fixed,    1- Variable,	2- Constant
	int nMaxBitrate;			//(KB/S)
}VideoSettings;

typedef struct TagImageSettings{
	StreamType streamType;
	int brightness;
	int contrast;
}ImageSettings;

typedef struct TagRawFrameSettings{
	int nWidth;
	int nHeight;
	int nFrameRate;		//fps
}RawFrameSettings;

typedef struct TagPresetMarker{
	int magic;				//0x44;
	int jsonFileLen;	    //
	char reserve[3];
	char presetIndex;		//1 2 3 ...
	char jsonFile[60*1024];
}PresetMarker;


typedef struct TagGrayAlarm{
	bool _bOpen;			//是否打开灰度报警
	bool _bTrack;			//是否追踪
	float	_value;			//高温值
	int	_tempCoefficient;	//温度系数
	int _objCount;			//目标数量, 1~4, 仅仅支持定制设备
}GrayAlarm;


typedef struct tagDSP_TO_NET_GRAY_ALARM_INFO
{
	unsigned int u32AlarmRectValidNum;						//报警目标的有效数量
	ZS_POINT stTopLeftOutImg[4];							//矩形左上点坐标
	ZS_POINT stDownRightOutImg[4];							//矩形右下点坐标
}DSP_TO_NET_GRAY_ALARM_INFO, *PDSP_TO_NET_GRAY_ALARM_INFO;


#if WINDOWS_SDK
typedef void (__stdcall *FunGetEvent)(HChannel hChannel,EventResult* pEventResult,GUI_MD_AREA_BCK* pGuiMdAreaBck);
#else
typedef void ( *FunGetEvent)(HChannel hChannel,EventResult* pEventResult,GUI_MD_AREA_BCK* pGuiMdAreaBck);
#endif

//////////////////////////////

enum PacketType{
	/****SCT_ChannelRead****/
	RTR_GetRawFrame = 1,		//void* param = new FrameInfo*  //After Get, Auto Clear
	RTR_GetJpgFrame,			//void* param = new FrameInfo*  //After Get, Auto Clear
	RTR_GetMtImgInfo,			//void* param = new MtImgInfo*
	RTR_GetMaxPointCount,		//void* param = int*
	RTR_GetMaxLineCount,		//void* param = int*
	RTR_GetMaxRectCount,		//void* param = int*
	RTR_GetPointInfo,			//void* param = new PointInfo , 	PointInfo._index = 0 1 2 ...;	
	RTR_GetLineInfo,			//void* param = new LineInfo,		LineInfo._index = 0 1 2 ...;
	RTR_GetRectInfo,			//void* param = new RectInfo,		RectInfo._index = 0 1 2 ...; 
	RTR_GetDeviceName,			//void* param = new char[32]
	RTR_GetAlarmInfo,			//void* param = new AlarmInfo，
	RTR_GetMtParaData,			//void* param = new MemData		MemData.pData = new char[10*1024];
	RTR_GetVideoSettings,		//void* param = new VideoSettings	VideoSettings.streamType = StreamType_Main or StreamType_Sub
	RTR_GetImageSettings,		//void* param = new ImageSettings	ImageSettings.streamType = StreamType_Main or StreamType_Sub
	RTR_GetRawFrameSettings,	//void* param = new RawFrameSettings
	RTR_GetTourPrest,			//void* param = new int
	RTR_GetBGRFrame,			//void* param = new FrameInfo*   //After Get, Auto Clear
	RTR_GetTempFrame,			//void* param = new FrameInfo*	 //内部执行灰度转温度操作，耗时操作
	RTR_GetGrayAlarmInfo,		//void* param = new DSP_TO_NET_GRAY_ALARM_INFO*  //灰度报警信息
	////////////////////////////////////

	////////////////////////////////////
	/****SCT_ChannelWrite****/
	RTW_SetRawFrameRate = 1000,	//void* param = unsigned char*
	RTW_SetUdpPort,				//void* param = unsigned short*
	RTW_SetRawDataSpeed,		//void* param = unsigned char*
	RTW_TransJpgFrame,			//void* param = 0 
	RTW_SetEncodeJpg,			//void* param = 0 
	RTW_SetJpgResolution,		//void* param = JPEG_SIZE*; //only support enum
	RTW_SendVirtualKey,			//void* param = VIRTUAL_KEYBOARD*
	RTW_EnableDrawingMarkersInDsp,//void* param = char*
	RTW_SendHeartBeat,			//void* param = 0 
	RTW_SetColorRule,			//void* param = unsigned char*
	RTW_SaveColorRule,			//void* param = 0 
	RTW_DoZero,					//void* param = 0 
	RTW_RefreshDeviceInfo,		//void* param = 0 
	RTW_SetDeviceName,			//void* param = new char[32];
	RTW_RebootDevice,			//void* param = 0
	RTW_AutoFocus,				//void* param = 0    
	RTW_SetFocusNear,			//void* param = 0	
	RTW_SetFocusFar,			//void* param = 0	 
	RTW_SetIpAddr,				//void* param = char [13]  ={ipV4[0],ipV4[1],ipV4[2],ipV4[3],mask[0],mask[1],mask[2],mask[3],gateway[0],gateway[1],gateway[2],gateway[3],dhcp} ; dhcp= 0 or 1	
	RTW_SetMtStall,				//void* param = char* , char nStall =  0 1 2 ...;  //生效需要几秒钟
	RTW_SetEmissivity,			//void* param = float* (float ftEmissivity)					//0.00~1.00
	RTW_SetBKTemp,				//void* param = float* (float ftBKTemper)					//摄氏度
	RTW_SetDistance,			//void* param = unsigned int*	(unsigned int u32Distant)   //分米
	RTW_SetHumidity,			//void* param = unsigned char* (unsigned char u8Hum)        //0~100
	RTW_SetReviseTemper,		//void* param = float* (float ftReviseTemper)				//摄氏度
	RTW_SetTransmission,		//void* param = float* (float ftTransmission)				//0.00~1.00
	RTW_SaveAllMtParaToFlash,	//void* param = 0
	RTW_ResetAllMtPara,			//void* param = 0
	RTW_SetAllMtPara,			//void* param = new MtAttributes
	RTW_ResetDevicePara,		//void* param = 0
	RTW_SetObjAttributes,		//void* param = new ObjAttributes,	 ObjAttributes.index =   0 1 2 ...;  
	RTW_SetPointPosition,		//void* param =	new PointPosition,	 PointPosition.index =   0 1 2 ...;  
	RTW_SetLineposition,		//void* param = new LinePosition,	 LinePosition.index =   0 1 2 ...; 
	RTW_SetRectposition,		//void* param = new RectPosition,	 RectPosition.index =   0 1 2 ...;
	RTW_ClearAllMtObj,			//void* param = 0 
	RTW_SetObjAlarmInfo,		//void* param = new AlarmInfo,
	RTW_SetImgAlarmInfo,		//void* param = new AlarmInfo
	RTW_SetBuadRS485,			//void* param = int*	
	RTW_SendDataRS485,			//void* param = SerialPortData*
	RTW_DoTour,				    //void* param = char*   (1,2,3...：Start  ;  0: Stop)
	RTW_SetPresetMarker,		//void* param = PresetMarker*    
	RTW_SetIntelligentAnalysis,		//void* param = EventConfig*
	RTW_EnableIntelligentAnalysis,	//void* param = int*    (1:enable, 0: disable)
	RTW_SaveIntelligentAnalysis,	//void* param = 0
	RTW_TransIntelligentAnalysis,	//void* param = 0
	RTW_ShowIntelligentAnalysis,	//void* param = int*	(1:show , 0:hide)
	RTW_SetVideoFrameRate,			//void* param = int*     0 1 2 ...;
	RTW_SetEncodePerformance,		//void* param = char[2]   ;  char[0]=index , char[1]=StreamType_Main or StreamType_Sub
	RTW_SetBitrateType,				//void* param = char[2]   ;  char[0]=index , char[1]=StreamType_Main or StreamType_Sub
	RTW_SetMaxBitrate,				//void* param = char[2]   ;  char[0]=MaxBitrate/128,  char[1]=StreamType_Main or StreamType_Sub
	RTW_SetImageSettings,			//void* param = new ImageSettings;	
	RTW_SetGrayAlarm,			    //void* param = new GrayAlarm;	//仅仅支持观察型设备
	RTW_SetFocusStop,				//void* param = 0;	
	RTW_StopEncodeJpg,				//void* param = 0;
	RTW_EnableAutoZeroing,			//void* param = char*   //1: enable;  0:disable
	RTW_SetImageGain = 1100,	    //void* param = int*      ;    //设置图像增益 0~254
	RTW_SetBaudRS232,			    //void* param = int*	
	RTW_SendDataRS232,			    //void* param = SerialPortData*
	RTW_SetDataStreamAttr,			//private

	//仅支持 Camera: "iThermal mini 600-50"
	RTW_DSP_ConnectInit = 5000,     //void* param = 0;		
	RTW_DSP_SetImgMode,				//void* param = int*	;//0:HDR ,  1:HIGH_TEMPER ,  2:LOW_TEMPER
	RTW_DSP_SetImgEnhanceValue,		//void* param = int*	;//0~16
	RTW_DSP_SetStallShutterUp		//void* param = 0;
};	

#if WINDOWS_SDK
	typedef void (__stdcall   *FunGetCmd)(HChannel hChannel,PacketType packetType , int ret);
	typedef void (__stdcall   *FunGetMtData)(HChannel hChannel,MT_POINT* pMtPoint,int pointCount,MT_LINE* pMtLine,int lineCount,MT_RECT* pMtRect,int rectCount,MtImgInfo* mtImgInfo);
#else
	typedef void (  *FunGetCmd)(HChannel hChannel,PacketType packetType , int ret);
	typedef void (  *FunGetMtData)(HChannel hChannel,MT_POINT* pMtPoint,int pointCount,MT_LINE* pMtLine,int lineCount,MT_RECT* pMtRect,int rectCount,MtImgInfo* mtImgInfo);
#endif


enum OptionType{
	OT_LastError,					//void* param = char*			//错误类型
	OT_LockMtData,					//void* param = int*			//锁定测温数据
	OT_SetUserData,					//void* param = long*			//设置用户数据
	OT_SetFunLogPrint,				//void* param = FunLogPrint		//运行日志
	OT_SetFunGetRaw ,				//void* param = FunGetRaw		//设置回调函数，原始帧回调
	OT_SetFunGetGray,				//void* param = FunGetGray		//设置回调函数，灰度帧回调
	OT_SetFunGetRGB,				//void* param = FunGetRGB		//设置回调函数，彩色帧回调
	OT_SetFunGetJpg	,				//void* param = FunGetJpg		//设置回调函数, JPG帧回调
	OT_SetFunGetCmd,				//void* param = FunGetCmd	    //设置回调函数, 设备命令反馈回调
	OT_SetFunGetMtData,				//void* param = FunGetMtData	//设置回调函数, 测温数据回调
	OT_SetFunGetEvent,				//void* param = FunGetEvent		//设置回调函数, 事件反馈
	OT_SetFunGetPztMarker,			//void* param = FunGetPztMarker //设置回调函数，巡航预置点
	OT_SetFunMtParaDataChanged,		//void* param = FunMtParaDataChanged //设置回调函数，MtParaDataChanged
	OT_SetFunDeviceSerialData,		//void* param = FunGetDeviceSerialData //设置回调函数
};

enum QueryType
{
	QT_RunState,				//void* param = int*    //运行状态
	QT_ConnectState,			//void* param = int*	//TCP链接状态
	QT_LastHeartBreakTime,		//void* param = float*	//最近的一次接受心跳的时间间隔，单位秒
};


#endif
