/*****************************************************************************
 * zs_MTLib.h
 *****************************************************************************/

#ifndef __ZS_MTLIB_H__
#define __ZS_MTLIB_H__

#ifdef DLL_IMPLEMENT 
#define SCT_MT_API extern __declspec(dllexport) 
#else 
#define SCT_MT_API extern __declspec(dllimport) 
#endif 

typedef unsigned char  		U8;
typedef	char  				S8;
typedef unsigned short int	U16;
typedef signed   short int	S16;
typedef unsigned int  		U32;
typedef signed int    		S32;


//typedef enum
//{
//	ZS_FAILURE = 0,                /*!< 0x00 - Generic success */
//	ZS_SUCCESS = 1,                /*!< 0x01 - Generic failure */
//} ZS_RESULT;


typedef	void *				ZS_MTLIBHANDLE;

typedef enum{
	RES_384X288	= 0,
	RES_640X480,
}IMG_RESOLUTION;

typedef enum{
	INSTRUMENT_ITHERMAL600	= 10600,
	INSTRUMENT_ITHERMAL300	= 10300,
}ZS_INSTRUMENT_TYPE;

typedef enum{
	LENS_TYPE_DEFAULT = 100,
	LENS_TYPE_CUSTOM1,
	LENS_TYPE_CUSTOM2,
	LENS_TYPE_END,
}LENS_TYPE;

typedef enum{
	STALL_TEMPER_LOWER = 0,
	STALL_TEMPER_HIGH,
}STALL_TYPE;

typedef enum{
	ZS_MTLIB_SUCESS	= 1,					// 成功
	ZS_MTLIB_MEMORY_NOT_ENOUGH,				//内存不够，例如：zs_MTLibOpen(ZS_MTLIBHANDLE * phMtLibHandle, void * pvdMem, U32 u32MemSize, void * pvdMtData)，第3个参数u32MemSize太小，没提供足够内存
	ZS_MTLIB_NULL_POINTER,					//输入指针为0
	ZS_MTLIB_INVALID_MTDATA,				//无效的测温数据，例如：zs_MTLibOpen(ZS_MTLIBHANDLE * phMtLibHandle, void * pvdMem, U32 u32MemSize, void * pvdMtData)，第4个参数pvdMtData提供的测温数据无效
	ZS_MTLIB_INVALID_LENS_TYPE,				//无效的镜头类型
	ZS_MTLIB_INVALID_STALL,					//无效的档位设置
	ZS_MTLIB_INVALID_TEMPER,				//无效的温度
}ZS_MTLIB_RESULT;


typedef struct tagINSTR_INFO_Struct
{
	U32 u32Size;				//测温数据字节数
	U32 u32MtDataVer;			//测温数据的版本号
	U32 u32InstrumentType;		//仪器类型
	U32 u32InstrumentID;		//仪器序列号
	U32 u32ImgResolution;		//图像分辨率
	U8	u8StallNo;				//当前档位
	U8	u8StallNum;				//档位数量
	U8	u8LensType;				//镜头类型号
	U8	u8Hum;					//湿度 1-100之间
	float ftStallMaxTemper;	//当前档位测温最大温度值
	float ftStallMinTemper;	//当前档位测温最小温度值
	float ftEmissivity;		//比辐射率
	float ftAmbientTemper;	//环温温度
	float ftBKTemper;		//目标背景温度
	U32 u32ObjDistX10;		//测温目标距离*10，单位为分米，例如1米距离，u32DistantX10=10;
	float ftTransCoff;
}INSTR_INFO;

#ifdef __cplusplus
extern "C" 
{
#endif

/************************************************************************************************************
 * ZS_MTLIB_RESULT zs_MTLibOpen(ZS_MTLIBHANDLE * phMtLibHandle, void * pvdMem, U32 u32MemSize, void * pvdMtData)
 * 函数描述：为测温工作的第一步，获取测温句柄，输入测温数据及所需要的内存。
 * 返回值：返回ZS_MTLIB_SUCESS表示成功，其它返回值查看具体错误提示
 * ZS_MTLIBHANDLE * phMtLibHandle：	输出，测温句柄的存储地址，该句柄在后续测温接口函数调用时要用到
 * void * pvdMem：					输入，u32MemSize字节数的内存首地址，例如  pvdMem = malloc(u32MemSize);
 * U32 u32MemSize：					输入，pvdMem所指向的内存字节数，通过 U32 zs_MTLibGetNeedMemSize(void)函数获取
 * void * pvdMtData：				输入，测温数据的首地址。
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibOpen(ZS_MTLIBHANDLE * phMtLibHandle, void * pvdMem, U32 u32MemSize, void * pvdMtData);


/*************************************************************************************************
 * ZS_MTLIB_RESULT zs_MTLibClose(ZS_MTLIBHANDLE hMtLibHandle)
 * 函数描述：测温关闭，收尾工作
 * 返回值：返回ZS_MTLIB_SUCESS表示成功，其它返回值查看具体错误提示
 * ZS_MTLIBHANDLE hMtLibHandle：	输入，测温句柄
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibClose(ZS_MTLIBHANDLE hMtLibHandle);

/*U32 zs_MTLibGetNeedMemSize(void)
 * 功能：基于现在的测温程序，测温数据的所占的内存（也即ZS_MTLIBHANDLE所指向的内存）字节数。 */
SCT_MT_API U32 zs_MTLibGetNeedMemSize(void);

/*ZS_MTLIB_RESULT zs_MTLibGetMtDataMemSize(ZS_MTLIBHANDLE hMtLibHandle, U32 *pu32MtDataMemSize)
 * 功能：获取hMtLibHandle所指向内存的字节数。
 * 返回值：返回ZS_MTLIB_SUCESS表示成功，其它返回值查看具体错误提示
 * ZS_MTLIBHANDLE hMtLibHandle：输入，测温内存句柄
 * U32 *pu32MtDataMemSize：输出，hMtLibHandle所指向内存的字节数
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetMtDataMemSize(ZS_MTLIBHANDLE hMtLibHandle, U32 *pu32MtDataMemSize);

/*ZS_MTLIB_RESULT zs_MtGetImgResolution(ZS_MTLIBHANDLE hMtLibHandle, U32 * pu32ImgResolution)
 * 返回true有效
 * U32 * pu32ImgResolution：		 输出，图像分辨率：640表示640X480, 384表示384X288； */
SCT_MT_API ZS_MTLIB_RESULT zs_MtGetImgResolution(ZS_MTLIBHANDLE hMtLibHandle, U32 * pu32ImgResolution);

/*ZS_MTLIB_RESULT zs_MtGetInstrumentInfo(ZS_MTLIBHANDLE hMtLibHandle, INSTR_INFO * pstInstrInfo)
 * 返回true有效
 * INSTR_INFO * pstInstrInfo：		 输出，仪器信息 */
SCT_MT_API ZS_MTLIB_RESULT zs_MtGetInstrumentInfo(ZS_MTLIBHANDLE hMtLibHandle, INSTR_INFO * pstInstrInfo);

/*ZS_MTLIB_RESULT zs_MTLibTemperToGray(ZS_MTLIBHANDLE hMtLibHandle, S16 * ps16Gray, float ftTemper)
 * 功能：温度转灰度,温度单位为摄氏度
 * 输入：ZS_MTLIBHANDLE hMtLibHandle：测温数据指针
 * 输出：S16 * ps16Gray, 转换后的灰度存储地址
 * 输入：float ftTemper，待转换的温度
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibTemperToGray(ZS_MTLIBHANDLE hMtLibHandle, S16 * ps16Gray, float ftTemper);

/*ZS_MTLIB_RESULT zs_MTLibGrayToTemper(ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper, S16 s16Gray)
 * 功能：灰度转换成温度，温度单位为摄氏
 * 输入：ZS_MTLIBHANDLE hMtLibHandle：测温数据指针
 * 输入：S16 s16Gray： 输入的灰度值
 * 输出： float * pftTemper：测出的温度值存放地址	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGrayToTemper(ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper, S16 s16Gray);

/////////////////////////////////////////////////////////////////////////////////////////
//								设置参数

/*ZS_MTLIB_RESULT zs_MTLibSetAmbientTemper( ZS_MTLIBHANDLE hMtLibHandle, float ftTemper )
 * 功能：设置环境温度			 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetAmbientTemper( ZS_MTLIBHANDLE hMtLibHandle, float ftTemper );

/*ZS_MTLIB_RESULT zs_MTLibSetBackgroundTemper(ZS_MTLIBHANDLE hMtLibHandle, float ftTemper )
 * 功能：设置背景温度			 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetBackgroundTemper(ZS_MTLIBHANDLE hMtLibHandle, float ftTemper );

/*ZS_MTLIB_RESULT zs_MTLibSetLensTransCoff( ZS_MTLIBHANDLE hMtLibHandle, float ftTransCoff )
 * 功能：设置外部光学传输系数		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetLensTransCoff( ZS_MTLIBHANDLE hMtLibHandle, float ftTransCoff );

/*ZS_MTLIB_RESULT zs_MTLibSetDistant( ZS_MTLIBHANDLE hMtLibHandle, U32 u32DistX10 )
 * 功能：设置距离,单位分米			 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetDistant( ZS_MTLIBHANDLE hMtLibHandle, U32 u32DistX10 );

/*ZS_MTLIB_RESULT zs_MTLibSetHumidity( ZS_MTLIBHANDLE hMtLibHandle, U8 u8Humidity )
 * 功能：设置湿度值，0-100之间					 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetHumidity( ZS_MTLIBHANDLE hMtLibHandle, U8 u8Humidity );

/*ZS_MTLIB_RESULT zs_MTLibSetEmissivity( ZS_MTLIBHANDLE hMtLibHandle, float ftEmissivity )
 * 功能：设置比辐射率，0.01-1.0之间			 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetEmissivity( ZS_MTLIBHANDLE hMtLibHandle, float ftEmissivity );

/*ZS_MTLIB_RESULT zs_MTLibSetEmissRevise( ZS_MTLIBHANDLE hMtLibHandle, float ftEmissRevise )
 * 功能：设置比辐射率修正值，如果黑体的比辐射率是0.96,则修正值为0.04.		*/
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetEmissRevise( ZS_MTLIBHANDLE hMtLibHandle, float ftEmissRevise );

/*ZS_MTLIB_RESULT zs_MTLibSetUserTemperRevise( ZS_MTLIBHANDLE hMtLibHandle, float ftRevTemper )
 * 功能：设置用户修正温度值，不同档位可设置不同的修正温度值，该值用于修正固定的温度偏差		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetUserTemperRevise( ZS_MTLIBHANDLE hMtLibHandle, float ftRevTemper );

/*ZS_MTLIB_RESULT zs_MTLibSetStallNum( ZS_MTLIBHANDLE hMtLibHandle, U8 u8StallNum )
 * 功能：设置档位的总数量。	该函数为设备端调用			 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetStallNum( ZS_MTLIBHANDLE hMtLibHandle, U8 u8StallNum );

/*ZS_MTLIB_RESULT zs_MTLibSetStallValue( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE enStall )
 * 功能：设置当前的档位，档位必须为STALL_TYPE其中的一个枚举值。 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetStallValue( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE enStall );

/*ZS_MTLIB_RESULT zs_MTLibSetLensType( ZS_MTLIBHANDLE hMtLibHandle, LENS_TYPE enLensType )
 * 功能：设置镜头的型号，该值必须为LENS_TYPE其中的一个枚举值。 		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetLensType( ZS_MTLIBHANDLE hMtLibHandle, LENS_TYPE enLensType );

////////////////////////////////////////////////////////////////////////////////////////
//								查询参数



/*U32 zs_MTLibGetProgramVersion( void )
 * 功能：获取程序版本值 	*/
SCT_MT_API U32 zs_MTLibGetProgramVersion( void );

/*U32 zs_MTLibGetDataVersion( ZS_MTLIBHANDLE hMtLibHandle )
 * 功能：获取hMtLibHandle内存数据版本值
 * 返回：0表示失败，hMtLibHandle非有效；否则，即为版本值	*/
SCT_MT_API U32 zs_MTLibGetDataVersion( ZS_MTLIBHANDLE hMtLibHandle );

/*ZS_MTLIB_RESULT zs_MTLibGetTemperRange( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE enStall, float * pftMinTemper, float * pftMaxTemper )
 * 功能：获取enStall档位的测温区间，即：测温区间在最低测温值（* pftMinTemper）与最高测温值（* pftMaxTemper）之间
 * STALL_TYPE enStall：输入，档位
 * float * pftMinTemper：输出，最低温度
 * float * pftMaxTemper：输出，最高温度	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetTemperRange( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE enStall, float * pftMinTemper, float * pftMaxTemper );

/*ZS_MTLIB_RESULT zs_MTLibGetAmbientTemper( ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper )
 * 功能：获取环境温度，这个温度是用户设置的	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetAmbientTemper( ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper );

/*ZS_MTLIB_RESULT zs_MTLibGetBackgroundTemp(ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper )
 * 功能：获取背景温度，这个温度是用户设置的	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetBackgroundTemp(ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper );

/*ZS_MTLIB_RESULT zs_MTLibGetInstrumentTemp(ZS_MTLIBHANDLE hMtLibHandle, float * pftTemper )
 * 功能：获取机内温度	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetInstrumentTemp(ZS_MTLIBHANDLE hMtLibHandle, float pftTemper[5] );

/*ZS_MTLIB_RESULT zs_MTLibGetDistant( ZS_MTLIBHANDLE hMtLibHandle, U32 * pu32DistX10 )
 * 功能：获取距离，这个距离是用户设置的，单位是分米。	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetDistant( ZS_MTLIBHANDLE hMtLibHandle, U32 * pu32DistX10 );

/*ZS_MTLIB_RESULT zs_MTLibGetHumidity( ZS_MTLIBHANDLE hMtLibHandle, U8 * pu8Humidity )
 * 功能：获取湿度值，0-100之间，该值是用户设置的。	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetHumidity( ZS_MTLIBHANDLE hMtLibHandle, U8 * pu8Humidity );

/*ZS_MTLIB_RESULT zs_MTLibGetEmissivity( ZS_MTLIBHANDLE hMtLibHandle, float * pftEmissivity )
 * 功能：获取比辐射率，0.01-1之间，该值是用户设置的。	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetEmissivity( ZS_MTLIBHANDLE hMtLibHandle, float * pftEmissivity );

/*ZS_MTLIB_RESULT zs_MTLibGetEmissRevise( ZS_MTLIBHANDLE hMtLibHandle, float * pftEmissRevise )
 * 功能：获取比辐射率修正值，误差主要由采集数据所用黑体的比辐射率决定,范围0-0.1；如果黑体的比辐射率是0.96,则修正值为0.04.	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetEmissRevise( ZS_MTLIBHANDLE hMtLibHandle, float * pftEmissRevise );

/*ZS_MTLIB_RESULT zs_MTLibGetUserTemperRevise( ZS_MTLIBHANDLE hMtLibHandle, float * pftRevTemper )
 * 功能：获取用户修正温度，该值是用户设置的。		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetUserTemperRevise( ZS_MTLIBHANDLE hMtLibHandle, float * pftRevTemper );

/*ZS_MTLIB_RESULT zs_MTLibGetStallNum( ZS_MTLIBHANDLE hMtLibHandle, U8 * pu8StallNum )
 * 功能：获取档位数量，即hMtLibHandle所指向内存测温数据支持的档位数量					 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetStallNum( ZS_MTLIBHANDLE hMtLibHandle, U8 * pu8StallNum );

/*ZS_MTLIB_RESULT zs_MTLibGetStallValue( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE * penStall )
 * 功能：获取当前档位，即hMtLibHandle所指向内存测温数据 的当前档位。		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetStallValue( ZS_MTLIBHANDLE hMtLibHandle, STALL_TYPE * penStall );

/*ZS_MTLIB_RESULT zs_MTLibGetLensType( ZS_MTLIBHANDLE hMtLibHandle, LENS_TYPE * penLensType )
 * 功能：获取镜头类型。	 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibGetLensType( ZS_MTLIBHANDLE hMtLibHandle, LENS_TYPE * penLensType );

/*************************************************************************
 * 以下是仅DSP程序用到的接口
 */
/*ZS_MTLIB_RESULT zs_MTLibRealTimeRefreshInstrumentTemper(ZS_MTLIBHANDLE hMtLibHandle)
 * 功能：仪器温度实时刷新的处理
 * 输入：ZS_MTLIBHANDLE hMtLibHandle：测温数据指针
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibRealTimeRefreshInstrumentTemper(ZS_MTLIBHANDLE hMtLibHandle);

/*ZS_MTLIB_RESULT zs_MTLibRealTimeRefreshBaseGray(ZS_MTLIBHANDLE hMtLibHandle)
 * 功能：实时刷新基准灰度
 * 输入：ZS_MTLIBHANDLE hMtLibHandle：测温数据指针
 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibRealTimeRefreshBaseGray(ZS_MTLIBHANDLE hMtLibHandle);

/*ZS_MTLIB_RESULT zs_MTLibSetTemperRise( ZS_MTLIBHANDLE hMtLibHandle, float ftTemperRise )
 * 功能：设置调零后的机内温升。 		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetTemperRise( ZS_MTLIBHANDLE hMtLibHandle, float ftTemperRise );

/*ZS_MTLIB_RESULT zs_MTLibSetGrayChange( ZS_MTLIBHANDLE hMtLibHandle, S16 s16GrayChange )
 * 功能：设置调零后的机内温升。 		 */
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetGrayChange( ZS_MTLIBHANDLE hMtLibHandle, S16 s16GrayChange );

SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetSensorTemperNormal(ZS_MTLIBHANDLE hMtLibHandle, U16 u16TemperSensor[8], float ftTemperSensor[8]);
SCT_MT_API ZS_MTLIB_RESULT zs_MTLibSetSensorTemperAfterShutter(ZS_MTLIBHANDLE hMtLibHandle, U16 u16TemperSensorSt[8], float ftTemperSensorSt[8]);

#ifdef __cplusplus
}
#endif

#endif /* __ZS_MTLIB_H__ */
