/*
*	Version:	 Channel SDK V3.0
*	DateTime:	 20180607
*	Operating System:  Windows, ubuntu\
*/

#ifndef SCT_CHANNEL_SDK_H
#define SCT_CHANNEL_SDK_H

#include "SCT_DataType.h"

#if WINDOWS_SDK

#ifdef DLL_IMPLEMENT 
#define SCT_API extern __declspec(dllexport) 
#else 
#define SCT_API extern __declspec(dllimport) 
#endif 

#else

#define SCT_API 

#endif


#ifdef __cplusplus
extern "C" 
{
#endif

/*
*********************************************************************	
*/
SCT_API char*		SCT_ChannelVersion();

SCT_API void		SCT_SearchDevice(FunBroadcastInfo funBroadcastInfo);

SCT_API int			SCT_ChannelInit(); 

SCT_API void		SCT_ChannelQuit();

SCT_API HChannel	SCT_ChannelCreate(); 

SCT_API void		SCT_ChannelDestory(HChannel hChannel) ;

SCT_API int			SCT_ChannelOpen(HChannel hChannel,OpenParams* openParams) 
	; 
SCT_API int			SCT_ChannelClose(HChannel hChannel) ;

SCT_API int			SCT_ChannelRead(HChannel hChannel,	 PacketType packetType,  void* param)  ;  

SCT_API int			SCT_ChannelWrite(HChannel hChannel,	 PacketType packetType,  void* param) ;

SCT_API int			SCT_ChannelSetOpt(HChannel hChannel, OptionType optionType, void* param);

SCT_API int			SCT_ChannelGetOpt(HChannel hChannel, OptionType optionType, void* param);

SCT_API int			SCT_ChannelQuery(HChannel hChannel, QueryType queryType, void* param);

/*
*********************************************************************	
*/



#ifdef __cplusplus
}
#endif

#endif
