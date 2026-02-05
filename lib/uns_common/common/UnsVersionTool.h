#ifndef _UNS_VERSIONTOOL_TOOL_H_
#define _UNS_VERSIONTOOL_TOOL_H_

const char* UnsBulidTime();
/************************************************************************************
buildTime = __DATE__
************************************************************************************/
void GetVersion(const int type, const char* dvsVersion, char* version, const char* buildTime);
void RecodeVersion(const char* logPath, int dvsType, const char* dvsVersion, const char* buildTime);

#endif //_UNS_VERSIONTOOL_TOOL_H_
