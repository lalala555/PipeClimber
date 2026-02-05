#include "OnvifSdk.h"
#include "../onvifProxy/wsdd_nsmap.h"
#include "../onvifProxy/soapH.h"
#include "../onvifProxy/wsseapi.h"
#include "SrodError.pb.h"

int OnvifGetDeviceUri(struct soap* soap, const char* p_ip, char* dvsUri, unsigned int dvsUriSize);
int OnvifGetMediaUri(struct soap* soap, const char* dvrUri,  char* mediaUri, unsigned int mediaUriSize);
int OnvifGetStreamToken(struct soap* soap, const char* mediaUri, unsigned int streamID, const char* user, const char* pwd, char* streamToken);
int OnvifGetStreamUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* streamUri);
int OnvifGetSnapshotUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* snapshotUri);
int OnvifSetSystemDateAndTime(struct soap* soap, const char* dvsUri, const char* user, const char* pwd);

void PrintSoapFault(const char* fun, const char* ip, int ret, struct soap* soap)
{
    const int nLength = 1024;
    char szErrorInfo[nLength] = { 0 };
    soap_sprint_fault(soap, szErrorInfo, nLength);

    printf("%s[%s] ret:%d, soap error:%d faultstring:%s\n", fun, ip, ret, soap->error, szErrorInfo);
}

#define MSG_NOSIGNAL 0

int GetStreamUri(const char* p_ip, const char* p_user, const char* p_pwd, int p_streamID, char* streamUri)
{
    struct soap* soap = soap_new();
    if (soap == NULL)
        return -__LINE__;

    soap->recv_timeout = 3;		//超过5秒钟没有数据就退出
    soap->socket_flags = MSG_NOSIGNAL;             /* socket recv() and send() flags, e.g. set to MSG_NOSIGNAL to disable sigpipe */
    soap->bind_flags = SO_REUSEADDR;               /* bind() SOL_SOCKET sockopt flags, e.g. set to SO_REUSEADDR to enable reuse */
    soap_set_namespaces(soap, namespaces);

    int nRet = -__LINE__;
    do
    {
        char szDvsUri[128] = {0};
        nRet = OnvifGetDeviceUri(soap, p_ip, szDvsUri, 128);
        if ( 0 != nRet)
        {
            PrintSoapFault("OnvifGetDeviceUri", p_ip, nRet, soap);
            break;
        }
        printf("uri: %s %s\n", p_ip, szDvsUri);
        OnvifSetSystemDateAndTime(soap, szDvsUri, p_user, p_pwd);

        char szMediaUri[128] = {0};
        nRet = OnvifGetMediaUri(soap, szDvsUri, szMediaUri, 128);
        if ( 0 != nRet)
        {
            PrintSoapFault("OnvifGetMediaUri", p_ip, nRet, soap);
            break;
        }
        printf("mediaUri: %s\n", szMediaUri);

        char szToken[32] = {0};
        nRet = OnvifGetStreamToken(soap, szMediaUri, p_streamID, p_user, p_pwd, szToken);
        if ( 0 != nRet)
        {
            PrintSoapFault("OnvifGetStreamToken", p_ip, nRet, soap);
            break;
        }
        printf("Stream: %d, Token: %s\n", p_streamID, szToken);

        nRet = OnvifGetStreamUri(soap, szMediaUri, szToken, p_user, p_pwd, streamUri);
        if ( 0 != nRet)
        {
            PrintSoapFault("OnvifGetStreamUri", p_ip, nRet, soap);
            break;
        }
        printf("StreamUri: %s\n", streamUri);
    }
    while (0);

    soap_destroy(soap); // remove deserialized class instances (C++ only)  清理反序列化的类实例
    soap_end(soap);		// clean up and remove deserialized data 清理反序列化的数据 （除类实例） 和临时数据清理
    soap_done(soap);    // 重置和分离上下文： 关闭网络连接和删除回调
    free(soap);         // 释放 soap 占用的资源

    return nRet;
}

int OnvifGetDeviceUri(struct soap* soap, const char* p_ip, char* dvsUri, unsigned int dvsUriSize)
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
    sprintf(szEndPoint, "soap.udp://%s:3702", p_ip);
    int result = soap_send___wsdd__Probe(soap, szEndPoint, NULL, &req);
    if (SOAP_OK != result)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    struct __wsdd__ProbeMatches resp;
    result = soap_recv___wsdd__ProbeMatches(soap, &resp);
    if (soap->error)
        return Srod::Error::SROD_ERR_NOT_READY;

    strcpy(dvsUri, resp.wsdd__ProbeMatches->ProbeMatch->XAddrs);

    return 0;
}
int OnvifGetMediaUri(struct soap* soap, const char* dvrUri,  char* mediaUri, unsigned int mediaUriSize)
{
    _tds__GetServices req;
    req.IncludeCapability = xsd__boolean__true_;

    _tds__GetServicesResponse resp;

    int nRet = soap_call___tds__GetServices(soap, dvrUri, NULL, &req, &resp);
    if (soap->error)
        return Srod::Error::SROD_ERR_NOT_READY;

    for (int i = 0; i < resp.__sizeService; ++i)
    {
        struct tds__Service* service = &resp.Service[i];
        const char* psz = strstr(service->Namespace, "media");
        if (NULL == psz)
            continue;

        if (0 == strlen(service->XAddr))
            return Srod::Error::SROD_ERR_NOT_SUPPORT;

        strcpy(mediaUri, service->XAddr);
        return 0;
    }

    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int OnvifGetStreamToken(struct soap* soap, const char* mediaUri, unsigned int streamID, const char* user, const char* pwd, char* streamToken)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    _trt__GetProfiles req;
    _trt__GetProfilesResponse resp;
    nRet = soap_call___trt__GetProfiles(soap, mediaUri, NULL, &req, &resp);
    if (soap->error)
        return Srod::Error::SROD_ERR_NOT_READY;

    if (resp.__sizeProfiles <= streamID)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    strcpy(streamToken, resp.Profiles[streamID].token);

    return 0;
}

int OnvifGetStreamUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* streamUri)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return Srod::Error::SROD_ERR_INVALID_PARAM;;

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
        return Srod::Error::SROD_ERR_NOT_READY;

    strcpy(streamUri, resp.MediaUri->Uri);

    return 0;
}

int OnvifGetSnapshotUri(struct soap* soap, const char* mediaUri, const char* token, const char* user, const char* pwd, char* snapshotUri)
{
    int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    if (soap->error)
        return Srod::Error::SROD_ERR_INVALID_PARAM;;

    _trt__GetSnapshotUri req;
    req.ProfileToken = (char*)soap_malloc(soap, strlen(token) + 1);
    strcpy(req.ProfileToken, token);

    _trt__GetSnapshotUriResponse resp;
    nRet = soap_call___trt__GetSnapshotUri(soap, mediaUri, NULL, &req, &resp);
    if (soap->error)
        return Srod::Error::SROD_ERR_NOT_READY;

    strcpy(snapshotUri, resp.MediaUri->Uri);

    return 0;
}

int OnvifSetSystemDateAndTime(struct soap* soap, const char* dvsUri, const char* user, const char* pwd)
{
    //int nRet = soap_wsse_add_UsernameTokenDigest(soap, NULL, user, pwd);
    //if (soap->error)
    //    return Srod::Error::SROD_ERR_INVALID_PARAM;

    //_tds__SetSystemDateAndTime req;
    //req.DateTimeType = tt__SetDateTimeType__Manual;
    //req.DaylightSavings = xsd__boolean__false_;
    //req.TimeZone = (tt__TimeZone*)soap_malloc(soap, sizeof(tt__TimeZone));
    //req.TimeZone->TZ = (char*)soap_malloc(soap, 16);
    //strcpy(req.TimeZone->TZ, "GMT0");

    //TsDateTime dateTime;
    //TcUnsTime::longTime2DataTime(TcUnsTime::GetSeconds(), dateTime);

    //req.UTCDateTime = (tt__DateTime*)soap_malloc(soap, sizeof(tt__DateTime));
    //req.UTCDateTime->Date = (tt__Date*)soap_malloc(soap, sizeof(tt__Date));
    //req.UTCDateTime->Date->Year = dateTime.Year;
    //req.UTCDateTime->Date->Month = dateTime.Month;
    //req.UTCDateTime->Date->Day = dateTime.Day;
    //req.UTCDateTime->Time = (tt__Time*)soap_malloc(soap, sizeof(tt__Time));
    //req.UTCDateTime->Time->Hour = dateTime.Hour;
    //req.UTCDateTime->Time->Minute = dateTime.Minute;
    //req.UTCDateTime->Time->Second = dateTime.Second;

    //_tds__SetSystemDateAndTimeResponse resp;
    //nRet = soap_call___tds__SetSystemDateAndTime(soap, dvsUri, NULL, &req, &resp);
    //if (soap->error)
    //    return Srod::Error::SROD_ERR_NOT_READY;

    return Srod::Error::SROD_ERR_SUCCESS;
}