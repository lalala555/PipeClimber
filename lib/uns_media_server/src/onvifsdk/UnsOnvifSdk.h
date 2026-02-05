#ifndef _UNS_ONVIF_SDK_H_
#define _UNS_ONVIF_SDK_H_

#include <string>

typedef unsigned int uint;
typedef std::string& strRef;
typedef const std::string& cstrRef;

int GetStreamUri(const char* dvsIP, unsigned short streamID, const char* user, const char* pwd, char* streamUri, char* snapshotUri = 0);

int SetSystemDateAndTime(const char* dvsIP, const char* user, const char* pwd);
int SetSystemDateAndTime(const char* dvsIP, const char* user, const char* pwd, uint seconds);

/*
获取云台控制的uri  和  profileToken
*/
int OnvifGetPtzUri(cstrRef dvsIP, unsigned short streamID, cstrRef user, cstrRef pwd, strRef ptzUri, strRef profileToken);
/*
云台停止
*/
int OnvifPtzStop(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef profileToken);
/*
控制云台上、下、左、右转和镜头变倍
*/
int OnvifPtzContinuousMove(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef profileToken, int horizontal, int vertical, int zoom);
/*
调用预置位
*/
int OnvifPtzGotoPreset(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef profileToken, cstrRef presetToken);

#endif //_UNS_ONVIF_SDK_H_


