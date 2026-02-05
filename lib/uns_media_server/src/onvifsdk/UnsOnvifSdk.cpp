#include "UnsOnvifSdk.h"
#include "wsdd_nsmap.h"
#include "USRError.h"
#include "soapH.h"
#include "wsseapi.h"
#include "UsrCommonConst.h"
#include "TcUnsTime.h"
#include <map>
#include "UnsOutputDebug.h"
typedef std::map<std::string, std::string> StringMap;

int OnvifGetDeviceUri(struct soap* soap, const char* dvsIP, char* dvsUri, unsigned int dvsUriSize);
int OnvifGetService(struct soap* soap, const char* dvrUri, StringMap& services);
int OnvifGetMediaUri(struct soap* soap, const char* dvrUri,  char* mediaUri, unsigned int mediaUriSize);
int OnvifGetStreamToken(struct soap* soap, const char* mediaUri, unsigned int streamID, const char* user, const char* pwd, char* streamToken);
int OnvifGetStreamUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* streamUri);
int OnvifGetSnapshotUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* snapshotUri);
int OnvifSetSystemDateAndTime(struct soap* soap, const char* dvsUri, const char* user, const char* pwd, uint seconds);

void PrintSoapFault(const char* fun, const char* ip, int ret, struct soap* soap)
{
    const int nLength = 1024;
    char szErrorInfo[nLength] = {0};
    soap_sprint_fault(soap, szErrorInfo, nLength);

    unsOutputDebug("%s[%s] ret:%d, soap error:%d faultstring:%s\n", fun, ip, ret, soap->error, szErrorInfo);
}

int GetStreamUri(const char* dvsIP, unsigned short streamID, const char* user, const char* pwd, char* streamUri, char* snapshotUri)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = USR_ERR_SYS_NOT_READY;
    do
    {
        char szDvsUri[128] = {0};
        nRet = OnvifGetDeviceUri(soap, dvsIP, szDvsUri, 128);
        if ( USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetDeviceUri", dvsIP, nRet, soap);
            break;
        }
        unsOutputDebug("uri: %s %s\n", dvsIP, szDvsUri);

        uint nSeconds = TcUnsTime::GetSeconds();
        nRet = OnvifSetSystemDateAndTime(soap, szDvsUri, user, pwd, nSeconds);
        if (USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifSetSystemDateAndTime", dvsIP, nRet, soap);
            break;
        }

        char szMediaUri[128] = {0};
        nRet = OnvifGetMediaUri(soap, szDvsUri, szMediaUri, 128);
        if ( USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetMediaUri", dvsIP, nRet, soap);
            break;
        }
        unsOutputDebug("mediaUri: %s\n", szMediaUri);

        char szToken[32] = {0};
        nRet = OnvifGetStreamToken(soap, szMediaUri, streamID, user, pwd, szToken);
        if ( USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetStreamToken", dvsIP, nRet, soap);
            break;
        }
        unsOutputDebug("Stream: %d, Token: %s\n", streamID, szToken);

        nRet = OnvifGetStreamUri(soap, szMediaUri, szToken, user, pwd, streamUri);
        if ( USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetStreamUri", dvsIP, nRet, soap);
            break;
        }
        unsOutputDebug("StreamUri: %s\n", streamUri);

        if (NULL != snapshotUri)
        {
            //抓拍URI获取失败时，不影响拉流主逻辑
            int nRet1 = OnvifGetSnapshotUri(soap, szMediaUri, szToken, user, pwd, snapshotUri);
            if (USR_SUCCESS != nRet)
            {
                PrintSoapFault("OnvifGetSnapshotUri", dvsIP, nRet, soap);
                break;
            }
            unsOutputDebug("SnapshotUri: %s\n", streamUri);
        }
    }
    while (0);

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return nRet;
}

int OnvifGetDeviceUri(struct soap* soap, const char* dvsIP, char* dvsUri, unsigned int dvsUriSize)
{
    struct SOAP_ENV__Header header;
    soap_default_SOAP_ENV__Header(soap, &header);

    srand((int)time(0));
    unsigned int randValue = rand() % 9000 + 1000;
    unsigned char macAddr[6] = {0x1, 0x2, 0x3, 0x4, 0x5, 0x6};
    char guid_string[100] = {"urn:uuid:65b25a17-ad22-4ec7-835e-da303f2904dc"};
    sprintf(guid_string, "urn:uuid:%ud68a-ad22-4ec7-835e-%02x%02x%02x%02x%02x%02x", randValue, macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

    header.wsa__MessageID = guid_string;
    header.wsa__To = (char*)"urn:schemas-xmlsoap-org:ws:2005:04:discovery";
    header.wsa__Action = (char*)"http://schemas.xmlsoap.org/ws/2005/04/discovery/Probe";
    soap->header = &header;

    struct wsdd__ScopesType sScope;
    soap_default_wsdd__ScopesType(soap, &sScope);
    sScope.__item = (char*)"";

    struct wsdd__ProbeType req;
    soap_default_wsdd__ProbeType(soap, &req);
    req.Scopes = &sScope;
    //req.Types = "tds:Device";
    req.Types = (char*)"dn:NetworkVideoTransmitter";

    char szEndPoint[128] = {0};
    sprintf(szEndPoint, "soap.udp://%s:3702", dvsIP);
    int result = soap_send___wsdd__Probe(soap, szEndPoint, NULL, &req);
    if (SOAP_OK != result)
        return USR_ERR_SYS_NOT_FOUND;

    struct __wsdd__ProbeMatches resp;
    result = soap_recv___wsdd__ProbeMatches(soap, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    strcpy(dvsUri, resp.wsdd__ProbeMatches->ProbeMatch->XAddrs);

    return USR_SUCCESS;
}

int OnvifGetService(struct soap* soap, const char* dvrUri, StringMap& services)
{
    _tds__GetServices req;
    req.IncludeCapability = xsd__boolean__true_;

    _tds__GetServicesResponse resp;
    int nRet = soap_call___tds__GetServices(soap, dvrUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    for (int i = 0; i < resp.__sizeService; ++i)
    {
        struct tds__Service* service = &resp.Service[i];
        services.insert(std::make_pair(service->Namespace, service->XAddr));
    }

    return USR_SUCCESS;
}

int OnvifGetMediaUri(struct soap* soap, const char* dvrUri,  char* mediaUri, unsigned int mediaUriSize)
{
    _tds__GetServices req;
    req.IncludeCapability = xsd__boolean__true_;

    _tds__GetServicesResponse resp;

    int nRet = soap_call___tds__GetServices(soap, dvrUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    for (int i = 0; i < resp.__sizeService; ++i)
    {
        struct tds__Service* service = &resp.Service[i];
        const char* psz = strstr(service->Namespace, "media");
        if (NULL == psz)
            continue;

        if (0 == strlen(service->XAddr))
            return USR_ERR_SYS_NOT_SUPPORT;

        strcpy(mediaUri, service->XAddr);
        return USR_SUCCESS;
    }

    return USR_ERR_SYS_NOT_FOUND;
}

int OnvifGetStreamToken(struct soap* soap, const char* mediaUri, unsigned int streamID, const char* user, const char* pwd, char* streamToken)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;

    _trt__GetProfiles req;
    _trt__GetProfilesResponse resp;
    nRet = soap_call___trt__GetProfiles(soap, mediaUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    if (resp.__sizeProfiles <= streamID)
        return USR_ERR_SYS_NOT_FOUND;

    strcpy(streamToken, resp.Profiles[streamID].token);

    return USR_SUCCESS;
}

int OnvifGetStreamUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* streamUri)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;;

    _trt__GetStreamUri req;
    req.StreamSetup = (struct tt__StreamSetup*)soap_malloc(soap, sizeof(struct tt__StreamSetup));
    req.StreamSetup->Stream = tt__StreamType__RTP_Unicast;
    req.StreamSetup->Transport = (struct tt__Transport*)soap_malloc(soap, sizeof(struct tt__Transport));
    req.StreamSetup->Transport->Protocol = tt__TransportProtocol__RTSP;
    req.StreamSetup->Transport->Tunnel = NULL;
    req.StreamSetup->__size = 0;
    req.StreamSetup->__any = NULL;
    req.StreamSetup->__anyAttribute = NULL;

    req.ProfileToken = (char*)soap_malloc(soap, strlen(token) + 1);
    strcpy(req.ProfileToken, token);

    _trt__GetStreamUriResponse resp;

    nRet = soap_call___trt__GetStreamUri(soap, mediaUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    strcpy(streamUri, resp.MediaUri->Uri);

    return USR_SUCCESS;
}

int OnvifGetSnapshotUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* snapshotUri)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;;

    _trt__GetSnapshotUri req;
    req.ProfileToken = (char*)soap_malloc(soap, strlen(token) + 1);
    strcpy(req.ProfileToken, token);

    _trt__GetSnapshotUriResponse resp;
    nRet = soap_call___trt__GetSnapshotUri(soap, mediaUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    strcpy(snapshotUri, resp.MediaUri->Uri);

    return USR_SUCCESS;
}

int SetSystemDateAndTime(const char* dvsIP, const char* user, const char* pwd)
{
    uint nSeconds = TcUnsTime::GetSeconds();
    return SetSystemDateAndTime(dvsIP, user, pwd, nSeconds);
}

int SetSystemDateAndTime(const char* dvsIP, const char* user, const char* pwd, uint seconds)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = USR_ERR_SYS_NOT_READY;
    do
    {
        char szDvsUri[128] = { 0 };
        nRet = OnvifGetDeviceUri(soap, dvsIP, szDvsUri, 128);
        if (USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetDeviceUri", dvsIP, nRet, soap);
            break;
        }

        nRet = OnvifSetSystemDateAndTime(soap, szDvsUri, user, pwd, seconds);
        if (USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifSetSystemDateAndTime", dvsIP, nRet, soap);
            break;
        }
    }
    while (0);

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return nRet;
}

int OnvifSetSystemDateAndTime(struct soap* soap, const char* dvsUri, const char* user, const char* pwd, uint seconds)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;

    _tds__SetSystemDateAndTime req;
    req.DateTimeType = tt__SetDateTimeType__Manual;
    req.DaylightSavings = xsd__boolean__false_;
    req.TimeZone = (tt__TimeZone*)soap_malloc(soap, sizeof(tt__TimeZone));
    req.TimeZone->TZ = (char*)soap_malloc(soap, 16);
    strcpy(req.TimeZone->TZ, "GMT0");

    TsDateTime dateTime;
    TcUnsTime::longTime2DataTime(seconds, dateTime);

    req.UTCDateTime = (tt__DateTime*)soap_malloc(soap, sizeof(tt__DateTime));
    req.UTCDateTime->Date = (tt__Date*)soap_malloc(soap, sizeof(tt__Date));
    req.UTCDateTime->Date->Year = dateTime.Year;
    req.UTCDateTime->Date->Month = dateTime.Month;
    req.UTCDateTime->Date->Day = dateTime.Day;
    req.UTCDateTime->Time = (tt__Time*)soap_malloc(soap, sizeof(tt__Time));
    req.UTCDateTime->Time->Hour = dateTime.Hour;
    req.UTCDateTime->Time->Minute = dateTime.Minute;
    req.UTCDateTime->Time->Second = dateTime.Second;

    _tds__SetSystemDateAndTimeResponse resp;
    nRet = soap_call___tds__SetSystemDateAndTime(soap, dvsUri, NULL, &req, &resp);
    if (soap->error)
        return USR_ERR_SYS_NOT_READY;

    return USR_SUCCESS;
}

std::string GetService(const StringMap &servicesMap, const char* service)
{
    StringMap::const_iterator iter = servicesMap.begin();
    for (; iter != servicesMap.end(); ++iter)
    {
        int nPos = iter->first.find(service);
        if (std::string::npos == nPos)
            continue;

        return iter->second;
    }
    return "";
}

int OnvifGetPtzUri(cstrRef dvsIP, unsigned short streamID, cstrRef user, cstrRef pwd, strRef ptzUri, strRef profileToken)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = USR_ERR_SYS_NOT_READY;
    do
    {
        char szDvsUri[128] = { 0 };
        nRet = OnvifGetDeviceUri(soap, dvsIP.c_str(), szDvsUri, 128);
        if (USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetDeviceUri", dvsIP.c_str(), nRet, soap);
            break;
        }

        StringMap servicesMap;
        nRet = OnvifGetService(soap, szDvsUri, servicesMap);
        if ( USR_SUCCESS != nRet)
            return nRet;

        std::string mediaUri = GetService(servicesMap, "media");
        ptzUri = GetService(servicesMap, "ptz");

        char szProfileToken[128] = {0};
        nRet = OnvifGetStreamToken(soap, mediaUri.c_str(), streamID, user.c_str(), pwd.c_str(), szProfileToken);
        if (USR_SUCCESS != nRet)
        {
            PrintSoapFault("OnvifGetStreamToken", dvsIP.c_str(), nRet, soap);
            break;
        }
        profileToken = szProfileToken;
    }
    while (0);

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return nRet;
}

int OnvifPtzStop(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef token)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user.c_str(), pwd.c_str());
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;

    _tptz__Stop tptz__Stop;
    tptz__Stop.ProfileToken = (char*)soap_malloc(soap, token.length() + 1);
    tptz__Stop.PanTilt = (xsd__boolean*)soap_malloc(soap, sizeof(xsd__boolean));
    tptz__Stop.Zoom = (xsd__boolean*)soap_malloc(soap, sizeof(xsd__boolean));
    strcpy(tptz__Stop.ProfileToken, token.c_str());
    *(tptz__Stop.PanTilt) = xsd__boolean__true_;
    *(tptz__Stop.Zoom) = xsd__boolean__true_;

    _tptz__StopResponse tptz__StopResponse;
    nRet = soap_call___tptz__Stop(soap, ptzUri.c_str(), NULL, &tptz__Stop, &tptz__StopResponse);
    if (SOAP_OK != nRet)
    {
        PrintSoapFault("ptz__Stop", ptzUri.c_str(), USR_ERR_SYS_HANDLE_FAILED, soap);
        return USR_ERR_SYS_HANDLE_FAILED;
    }

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return USR_SUCCESS;
}
int OnvifPtzContinuousMove(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef token, int horizontal, int vertical, int zoom)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user.c_str(), pwd.c_str());
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;

    _tptz__ContinuousMove tptz__ContinuousMove;
    tptz__ContinuousMove.ProfileToken = (char*)soap_malloc(soap, token.length() + 1);
    tptz__ContinuousMove.Velocity = (tt__PTZSpeed*)soap_malloc(soap, sizeof(tt__PTZSpeed));
    tptz__ContinuousMove.Timeout = NULL;

    strcpy(tptz__ContinuousMove.ProfileToken, token.c_str());

    tptz__ContinuousMove.Velocity->PanTilt = NULL;
    tptz__ContinuousMove.Velocity->Zoom = NULL;
    if (horizontal != 0 || vertical != 0)
    {
        tptz__ContinuousMove.Velocity->PanTilt = (tt__Vector2D*)soap_malloc(soap, sizeof(tt__Vector2D));
        tptz__ContinuousMove.Velocity->PanTilt->x = horizontal;
        tptz__ContinuousMove.Velocity->PanTilt->y = vertical;
        tptz__ContinuousMove.Velocity->PanTilt->space = NULL;
    }
    if (zoom != 0)
    {
        tptz__ContinuousMove.Velocity->Zoom = (tt__Vector1D*)soap_malloc(soap, sizeof(tt__Vector1D));
        tptz__ContinuousMove.Velocity->Zoom->x = zoom;
        tptz__ContinuousMove.Velocity->Zoom->space = NULL;
    }

    _tptz__ContinuousMoveResponse tptz__ContinuousMoveResponse;
    nRet = soap_call___tptz__ContinuousMove(soap, ptzUri.c_str(), NULL, &tptz__ContinuousMove, &tptz__ContinuousMoveResponse);
    if (SOAP_OK != nRet)
    {
        PrintSoapFault("ptz__Stop", ptzUri.c_str(), USR_ERR_SYS_HANDLE_FAILED, soap);
        return USR_ERR_SYS_HANDLE_FAILED;
    }

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return USR_SUCCESS;
}
int OnvifPtzGotoPreset(cstrRef ptzUri, cstrRef user, cstrRef pwd, cstrRef token, cstrRef presetToken)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return USR_ERR_SYS_NOT_READY;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user.c_str(), pwd.c_str());
    if (soap->error)
        return USR_ERR_SYS_BAD_PARAM;

    _tptz__GotoPreset tptz__GotoPreset;
    tptz__GotoPreset.ProfileToken = (char*)soap_malloc(soap, token.length() + 1);
    tptz__GotoPreset.PresetToken = (char*)soap_malloc(soap, presetToken.length() + 1);
    tptz__GotoPreset.Speed = NULL;

    strcpy(tptz__GotoPreset.ProfileToken, token.c_str());
    strcpy(tptz__GotoPreset.PresetToken, presetToken.c_str());

    _tptz__GotoPresetResponse tptz__GotoPresetResponse;
    nRet = soap_call___tptz__GotoPreset(soap, ptzUri.c_str(), NULL, &tptz__GotoPreset, &tptz__GotoPresetResponse);
    if (SOAP_OK != nRet)
    {
        PrintSoapFault("ptz__Stop", ptzUri.c_str(), USR_ERR_SYS_HANDLE_FAILED, soap);
        return USR_ERR_SYS_HANDLE_FAILED;
    }

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return USR_SUCCESS;
}