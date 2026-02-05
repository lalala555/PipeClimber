#include "RecordXML.h"
#include "USRError.h"
#include <stdio.h>

RecordXML::RecordXML(void)
    : m_pDocument(NULL)
    , m_pMockConfigElement(NULL)
{
}

RecordXML::~RecordXML(void)
{
}

int RecordXML::LoadFile(const char* configFile)
{
    if (NULL == configFile)
        return USR_ERR_SYS_NULL_POINTER;

    if (NULL == m_pDocument)
        m_pDocument = new tinyxml2::XMLDocument();

    FILE* pf = fopen(configFile, "r");
    if (NULL == pf)
        return USR_ERR_FILE_OPEN_FAILED;

    tinyxml2::XMLError err = m_pDocument->LoadFile(pf);
    if (tinyxml2::XML_SUCCESS != err)
    {
        fclose(pf);
        return USR_ERR_FILE_OPEN_FAILED;
    }

    m_pMockConfigElement = m_pDocument->FirstChildElement("RecordConfig");
    if (NULL == m_pMockConfigElement)
    {
        fclose(pf);
        return USR_ERR_SYS_NOT_FOUND;
    }
    InitXmlDocument();
    fclose(pf);
    return USR_SUCCESS;
}
int RecordXML::Save(const char* configFile)
{
    if (NULL == configFile)
        return USR_ERR_SYS_NOT_FOUND;

    if (NULL == m_pDocument)
        return USR_ERR_SYS_NOT_READY;

    FILE* pf = fopen(configFile, "w+");
    if (NULL == pf)
        return USR_ERR_FILE_OPEN_FAILED;

    tinyxml2::XMLPrinter printer(pf);
    m_pDocument->Print(&printer);
    m_pDocument->Print();

    printf("%s\n", printer.CStr());

    if (NULL != pf)
    {
        fclose(pf);
        pf = NULL;
    }
    return USR_SUCCESS;
}
void RecordXML::Reset()
{
    if (NULL != m_pDocument)
    {
        delete m_pDocument;
        m_pDocument = NULL;
    }
    m_pMockConfigElement = NULL;
}

int RecordXML::GetEncordType(ushort& codec)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    const char* codectype = NULL;
    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("EncodeType");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    const tinyxml2::XMLAttribute* pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "Type"))
            codectype = pAttr->Value();
        pAttr = pAttr->Next();
    }
    if (0 == strcmp(codectype, "H264"))
        codec = 1;
    else if (0 == strcmp(codectype, "H265") || 0 == strcmp(codectype, "HEVC"))
        codec = 2;

    return USR_SUCCESS;
}

int RecordXML::GetEnableQSV(bool& qsvflag)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("EnableQSV");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    if (1 == pElement->IntText())
        qsvflag = true;
    else
        qsvflag = false;
    return USR_SUCCESS;
}

int RecordXML::GetGopSzie(ushort& gop)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("GopSzie");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    gop = pElement->IntText();
    return USR_SUCCESS;
}

int RecordXML::GetFrameRate(ushort& rate)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("FrameRate");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    rate = pElement->IntText();
    return USR_SUCCESS;
}

int RecordXML::GetQMinQMax(ushort& qmin, ushort& qmax)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("H264");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    tinyxml2::XMLElement* pItem = pElement->FirstChildElement("QMinQMax");
    const tinyxml2::XMLAttribute* pAttr = pItem->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "QMin"))
            qmin = pAttr->UnsignedValue();
        else if (0 == strcmp(pAttr->Name(), "QMax"))
            qmax = pAttr->UnsignedValue();
        pAttr = pAttr->Next();
    }
    return USR_SUCCESS;
}

int RecordXML::GetQuality(ushort& quality)
{
    if (NULL == m_pMockConfigElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pMockConfigElement->FirstChildElement("H265");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    tinyxml2::XMLElement* pItem = pElement->FirstChildElement("Quality");
    quality = pItem->IntText();
    return USR_SUCCESS;
}

int RecordXML::InitXmlDocument()
{
    if (NULL != m_pDocument)
        return USR_SUCCESS;

    m_pDocument = new tinyxml2::XMLDocument();
    m_pDocument->InsertFirstChild(m_pDocument->NewDeclaration());  // 申明 XML 文件头，默认为UTF-8格式
    if (NULL == m_pDocument)
        return USR_ERR_SYS_NOT_READY;

    m_pMockConfigElement = m_pDocument->NewElement("RecordConfig");
    m_pDocument->InsertEndChild(m_pMockConfigElement);

    return USR_SUCCESS;
}

//void RecordXML::SetFaultConfigXml()
//{
//    InitXmlDocument();
//    SetUnsAddr("192.168.1.186", 5656);
//    SetLoginInfo("root", "123456");
//    SetMockMedia(0);
//    SetSdkLoop(0, 3, 1, 10);
//    TsAlarmPolicy mockAlarm = { 0 };
//    mockAlarm.applyToAll = 1;
//    mockAlarm.nItemNum = 9;
//
//    for (int i = 0; i < 9; i++)
//    {
//        mockAlarm.arrItem[i].bEnable = true;
//        mockAlarm.arrItem[i].bType = ENM_BATTERY_PRIMARY + i;
//        mockAlarm.arrItem[i].nAlarmThreshold = 100;
//        mockAlarm.arrItem[i].nEarlyWarning = 80;
//        mockAlarm.arrItem[i].nInterval = 60;
//    }
//
//    SetMockAlarm(mockAlarm);
//
//    TsRobotInfo robotInfo = { 0 };
//    TsMediaChannelInfo  channelInfo = { 0 };
//    strcpy(robotInfo.sName, "mockRobot");
//    strcpy(robotInfo.sRobotID, "mhl0031");
//    strcpy(robotInfo.sType, "gl");
//    strcpy(robotInfo.sModel, "mock_model");
//    robotInfo.nMaxSpeed = 10.1;
//    robotInfo.nRatedSpeed = 5.5;
//    robotInfo.bSupportedThermal = true;
//    robotInfo.nPtzNum = 0;
//    robotInfo.nArmType = 1;
//    robotInfo.nSensorType = 0;
//    channelInfo.nCameraNum = 4;
//
//    strcpy(channelInfo.sRobotID, "mhl0031");
//    strcpy(channelInfo.arrIPCameraInfo[0].sIP, "192.168.1.64");
//    strcpy(channelInfo.arrIPCameraInfo[1].sIP, "192.168.1.66");
//    strcpy(channelInfo.arrIPCameraInfo[2].sIP, "192.168.1.62");
//    strcpy(channelInfo.arrIPCameraInfo[3].sIP, "192.168.1.65");
//
//    for (int i = 0; i < channelInfo.nCameraNum; i++)
//    {
//        channelInfo.arrIPCameraInfo[i].uPort = 30001;
//        channelInfo.arrIPCameraInfo[i].uChannelID = i + 1;
//        sprintf(channelInfo.arrIPCameraInfo[i].sName, "channel_%d", i + 1);
//        strcpy(channelInfo.arrIPCameraInfo[i].sUser, "admin");
//        strcpy(channelInfo.arrIPCameraInfo[i].sPwd, "admin123");
//    }
//
//    SetRobotInfo(robotInfo, channelInfo);
//
//    Save("MockConf.xml");
//}

