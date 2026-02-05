#include "tinyxml2.h"
#include "UsrTourReportXml.h"
#include "USRError.h"

UsrTourReportXml::UsrTourReportXml(void)
    : m_pDocument(NULL)
{
    Reset();
    InitXmlDocument();
}

UsrTourReportXml::~UsrTourReportXml(void)
{
    Reset();
}

void UsrTourReportXml::Reset()
{
    if (NULL != m_pDocument)
    {
        delete m_pDocument;
        m_pDocument = NULL;
    }
    m_pTourReportElement = NULL;
    m_pTourStatusElement = NULL;
    m_pAlarmInfoListElement = NULL;
    m_pAlarmInfoElement = NULL;
    m_pRoadbaseDvsInfoListElement = NULL;
    m_pRoadbaseDvsInfoElement = NULL;
    m_pTourStationListElement = NULL;
    m_pTourStationElement = NULL;
    m_pTourActionElement = NULL;
    m_pSnapshotPositionElement = NULL;
}

int UsrTourReportXml::SetTourTask(const TsTourTask& tourTask)
{
    if (USR_SUCCESS != InitXmlDocument())
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pDocument->NewElement("TourTask");
    m_pTourReportElement->InsertEndChild(pElement);

    pElement->SetAttribute("taskName", tourTask.sName);
    pElement->SetAttribute("tourType", tourTask.nTourType);
    pElement->SetAttribute("robotID", tourTask.sRobotID);
    return USR_SUCCESS;
}
int UsrTourReportXml::SetTourLine(const TsTourLine& tourLine)
{
    if (USR_SUCCESS != InitXmlDocument())
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pDocument->NewElement("TourLine");
    m_pTourReportElement->InsertEndChild(pElement);

    pElement->SetAttribute("lineName", tourLine.sName);
    return USR_SUCCESS;
}
int UsrTourReportXml::UnpdateTourStatus(const TsTourStatus& tourStatus)
{
    if (USR_SUCCESS != InitXmlDocument())
        return USR_ERR_SYS_NOT_READY;

    if (NULL == m_pTourStatusElement)
    {
        m_pTourStatusElement = m_pDocument->NewElement("TourStatus");
        m_pTourReportElement->InsertEndChild(m_pTourStatusElement);

        //m_pTourStatusElement->SetAttribute("taskID", tourStatus.nTaskID);
        m_pTourStatusElement->SetAttribute("taskName", tourStatus.szTaskName);
        m_pTourStatusElement->SetAttribute("tourType", tourStatus.nTourType);
        m_pTourStatusElement->SetAttribute("isAnalysis", tourStatus.bIsIntelligentAnalysis);
        m_pTourStatusElement->SetAttribute("robotID", tourStatus.sRobotID);
        m_pTourStatusElement->SetAttribute("robotName", tourStatus.sRobotName);
        m_pTourStatusElement->SetAttribute("beginTime", tourStatus.nBeginTime);
        m_pTourStatusElement->SetAttribute("endTime", tourStatus.nUpdateTime);
        m_pTourStatusElement->SetAttribute("DetectedNum", tourStatus.nDetectedNum);
        m_pTourStatusElement->SetAttribute("TotalStationNum", tourStatus.nTotalStationNum);
        m_pTourStatusElement->SetAttribute("status", tourStatus.nStatus);
        m_pTourStatusElement->SetAttribute("statusParam", tourStatus.nStatusParam);
        m_pTourStatusElement->SetAttribute("errCode", tourStatus.nErrCode);
        //m_pTourStatusElement->SetAttribute("", tourStatus.sFile[MAX_FILE_NAME_LEN]);
        //m_pTourStatusElement->SetAttribute("", tourStatus.nFileLen);
    }
    else
    {
        //tinyxml2 中会对重名属性做替换
        m_pTourStatusElement->SetAttribute("endTime", tourStatus.nUpdateTime);
        m_pTourStatusElement->SetAttribute("DetectedNum", tourStatus.nDetectedNum);
        m_pTourStatusElement->SetAttribute("TotalStationNum", tourStatus.nTotalStationNum);
        m_pTourStatusElement->SetAttribute("status", tourStatus.nStatus);
        m_pTourStatusElement->SetAttribute("statusParam", tourStatus.nStatusParam);
    }
    return USR_SUCCESS;
}

int UsrTourReportXml::AddAlarmInfo(const TsAlarmInfo& alarmInfo)
{
    if (NULL == m_pAlarmInfoListElement)
    {
        if (USR_SUCCESS != InitXmlDocument())
            return USR_ERR_SYS_NOT_READY;

        m_pAlarmInfoListElement = m_pDocument->NewElement("AlarmInfoList");
        m_pTourReportElement->InsertEndChild(m_pAlarmInfoListElement);
    }

    m_pAlarmInfoElement = m_pDocument->NewElement("AlarmInfo");
    m_pAlarmInfoListElement->InsertEndChild(m_pAlarmInfoElement);

    m_pAlarmInfoElement->SetAttribute("robotID", alarmInfo.szAlarmID);
    m_pAlarmInfoElement->SetAttribute("type", alarmInfo.cType);
    m_pAlarmInfoElement->SetAttribute("alarmLevel", alarmInfo.cAlarmLevel);
    m_pAlarmInfoElement->SetAttribute("alarmValue", alarmInfo.nAlarmValue);
    m_pAlarmInfoElement->SetAttribute("alarmTime", (int64_t)alarmInfo.nAlarmTime);
    m_pAlarmInfoElement->SetAttribute("location", alarmInfo.nLocation);
    m_pAlarmInfoElement->SetAttribute("pipeGalleryName", alarmInfo.sPipeGalleryName);
    m_pAlarmInfoElement->SetAttribute("alarmSource", alarmInfo.szAlarmSource);
    return USR_SUCCESS;
}

int UsrTourReportXml::AddRoadbaseDvsInfo(const TsLevelSensorStatus& levelSensorStatus)
{
    if (NULL == m_pRoadbaseDvsInfoListElement)
    {
        if (USR_SUCCESS != InitXmlDocument())
            return USR_ERR_SYS_NOT_READY;

        m_pRoadbaseDvsInfoListElement = m_pDocument->NewElement("RoadbaseDvsInfoList");
        m_pTourReportElement->InsertEndChild(m_pRoadbaseDvsInfoListElement);
    }

    tinyxml2::XMLElement* pElement = m_pDocument->NewElement("LevelSensor");
    m_pRoadbaseDvsInfoListElement->InsertEndChild(pElement);

    const TsRoadbase* roadbase = &levelSensorStatus.roadbase;
    pElement->SetAttribute("roadbaseID", roadbase->nRoadbaseID);
    pElement->SetAttribute("s2eID", roadbase->nS2EID);
    pElement->SetAttribute("galleryID", roadbase->nGalleryID);
    pElement->SetAttribute("roadbaseType", roadbase->nRoadbaseType);
    pElement->SetAttribute("name", roadbase->sName);
    pElement->SetAttribute("location", roadbase->nLocation);
    pElement->SetAttribute("status", roadbase->nStatus);
    pElement->SetAttribute("detectinValue", levelSensorStatus.nDetectinValue);
    pElement->SetAttribute("zeroOffset", levelSensorStatus.nZeroOffset);
    pElement->SetAttribute("detectSec", levelSensorStatus.nDetectSec);
    pElement->SetAttribute("galleryName", levelSensorStatus.szGalleryName);
    return USR_SUCCESS;
}

int UsrTourReportXml::AddTourStation(const TsTourStation& tourStation)
{
    if (NULL == m_pTourStationListElement)
    {
        if (USR_SUCCESS != InitXmlDocument())
            return USR_ERR_SYS_NOT_READY;

        m_pTourStationListElement = m_pDocument->NewElement("TourStationList");
        m_pTourReportElement->InsertEndChild(m_pTourStationListElement);
    }

    m_pTourStationElement = m_pDocument->NewElement("TourStation");
    m_pTourStationListElement->InsertEndChild(m_pTourStationElement);

    m_pTourStationElement->SetAttribute("stationName", tourStation.sName);
    m_pTourStationElement->SetAttribute("location", tourStation.nBeginLocation);
    m_pTourStationElement->SetAttribute("endLocation", tourStation.nEndLocation);
    m_pTourStationElement->SetAttribute("speed", tourStation.nSpeed);
    return USR_SUCCESS;
}
int UsrTourReportXml::AddTourAction(const TsTourAction& tourAction)
{
    if (NULL == m_pTourStationElement)
        return USR_ERR_SYS_NOT_READY;

    m_pTourActionElement = m_pDocument->NewElement("TourAction");
    m_pTourStationElement->InsertEndChild(m_pTourActionElement);

    m_pTourActionElement->SetAttribute("mountDvsType", tourAction.cType);
    m_pTourActionElement->SetAttribute("actionName", tourAction.sName);
    m_pTourActionElement->SetAttribute("detectedDvsType", tourAction.nDetectedDvsType);
    return USR_SUCCESS;
}
int UsrTourReportXml::AddSample(const TsSensorInfo& sensorInfo, uint sampleSeconds)
{
    if (NULL == m_pTourActionElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pSampleElement = m_pDocument->NewElement("SensorInfo");
    m_pTourActionElement->InsertEndChild(pSampleElement);
    pSampleElement->SetAttribute("time", sampleSeconds);

    InsertSensorItem("O2", sensorInfo.O2, pSampleElement);
    InsertSensorItem("CH4", sensorInfo.CH4, pSampleElement);
    InsertSensorItem("H2S", sensorInfo.H2S, pSampleElement);
    InsertSensorItem("NH3", sensorInfo.NH3, pSampleElement);
    InsertSensorItem("temperature", sensorInfo.temperature, pSampleElement);
    InsertSensorItem("humidity", sensorInfo.humidity, pSampleElement);
    return USR_SUCCESS;
}
void UsrTourReportXml::InsertSensorItem(const char* itemName, const TsSensorItem& sensorItem, tinyxml2::XMLElement* parentElement)
{
    if (!sensorItem.enable)
        return;

    tinyxml2::XMLElement* pElement = m_pDocument->NewElement(itemName);
    parentElement->InsertEndChild(pElement);

    pElement->SetAttribute("value", sensorItem.value);
    pElement->SetAttribute("analysis", sensorItem.analysis);
}
int UsrTourReportXml::AddSample(const TsSnapshotPosition& position, const TsSnapshotSample* arrSample, int sampleNum)
{
    if (NULL == m_pTourActionElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pSnapshotPositionElement = m_pDocument->NewElement("SnapshotPosition");
    m_pTourActionElement->InsertEndChild(pSnapshotPositionElement);

    pSnapshotPositionElement->SetAttribute("arm1", position.tsArmAngle.arm1);
    pSnapshotPositionElement->SetAttribute("arm2", position.tsArmAngle.arm2);
    pSnapshotPositionElement->SetAttribute("arm3", position.tsArmAngle.arm3);
    pSnapshotPositionElement->SetAttribute("arm4", position.tsArmAngle.arm4);
    pSnapshotPositionElement->SetAttribute("arm5", position.tsArmAngle.arm5);
    pSnapshotPositionElement->SetAttribute("arm6", position.tsArmAngle.arm6);
    pSnapshotPositionElement->SetAttribute("zoom", position.nZoom);
    pSnapshotPositionElement->SetAttribute("thermal", position.cThermal);

    InsertSnapshotSampleElement(pSnapshotPositionElement, arrSample, sampleNum);
    return USR_SUCCESS;
}
int UsrTourReportXml::InsertSnapshotSampleElement(tinyxml2::XMLElement* snapshotPositionElement, const TsSnapshotSample* arrSample, int sampleNum)
{
    if (NULL == snapshotPositionElement)
        return USR_ERR_SYS_NOT_READY;

    for (int i = 0; i < sampleNum; ++i)
    {
        const TsSnapshotSample* pSample = &arrSample[i];

        tinyxml2::XMLElement* pSampleElement = m_pDocument->NewElement("SnapshotSample");
        snapshotPositionElement->InsertEndChild(pSampleElement);

        pSampleElement->SetAttribute("image", pSample->sImage);
        pSampleElement->SetAttribute("analysis", pSample->sAnalysis);
        if (pSample->tsThermal.enable)
        {
            pSampleElement->SetAttribute("thermal", pSample->tsThermal.value);
            pSampleElement->SetAttribute("thermalAnalysis", pSample->tsThermal.analysis);
        }
        pSampleElement->SetAttribute("time", pSample->nSeconds);
    }
    return USR_SUCCESS;
}
int UsrTourReportXml::Save(const char* reportFile)
{
    if (NULL == reportFile)
        return USR_ERR_SYS_NOT_FOUND;

    if (NULL == m_pDocument)
        return USR_ERR_SYS_NOT_READY;

    FILE* pf = fopen(reportFile, "w+");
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

int UsrTourReportXml::InitXmlDocument()
{
    if (NULL != m_pDocument)
        return USR_SUCCESS;

    m_pDocument = new tinyxml2::XMLDocument();
    m_pDocument->InsertFirstChild(m_pDocument->NewDeclaration());  // 申明 XML 文件头，默认为UTF-8格式
    if (NULL == m_pDocument)
        return USR_ERR_SYS_NOT_READY;

    m_pTourReportElement = m_pDocument->NewElement("TourReport");
    m_pDocument->InsertEndChild(m_pTourReportElement);

    return USR_SUCCESS;
}


int UsrTourReportXml::LoadFile(const char* reportFile)
{
    if (NULL == reportFile)
        return USR_ERR_SYS_NULL_POINTER;

    if (NULL == m_pDocument)
        m_pDocument = new tinyxml2::XMLDocument();

    FILE* pf = fopen(reportFile, "r");
    if (NULL == pf)
        return USR_ERR_FILE_OPEN_FAILED;

    tinyxml2::XMLError err = m_pDocument->LoadFile(pf);
    if (tinyxml2::XML_SUCCESS != err)
    {
        fclose(pf);
        return USR_ERR_FILE_OPEN_FAILED;
    }

    m_pTourReportElement = m_pDocument->FirstChildElement("TourReport");
    if (NULL == m_pTourReportElement)
    {
        fclose(pf);
        return USR_ERR_SYS_NOT_FOUND;
    }

    fclose(pf);
    return USR_SUCCESS;
}

int UsrTourReportXml::GetTourTask(TsTourTask& tourTask)
{
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pTourReportElement->FirstChildElement("TourTask");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    const tinyxml2::XMLAttribute* pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "taskName"))
            strcpy(tourTask.sName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "tourType"))
            tourTask.nTourType = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "robotID"))
            strcpy(tourTask.sRobotID, pAttr->Value());

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}
int UsrTourReportXml::GetTourLine(TsTourLine& tourLine)
{
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pTourReportElement->FirstChildElement("TourLine");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    const tinyxml2::XMLAttribute* pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "lineName"))
            strcpy(tourLine.sName, pAttr->Value());

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}
int UsrTourReportXml::GetTourStatus(TsTourStatus& tourStatus)
{
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pElement = m_pTourReportElement->FirstChildElement("TourStatus");
    if (NULL == pElement)
        return USR_ERR_SYS_NOT_FOUND;

    const tinyxml2::XMLAttribute* pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "taskName"))
            strcpy(tourStatus.szTaskName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "tourType"))
            tourStatus.nTourType = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "isAnalysis"))
            tourStatus.bIsIntelligentAnalysis = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "robotID"))
            strcpy(tourStatus.sRobotID, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "robotName"))
            strcpy(tourStatus.sRobotName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "beginTime"))
            tourStatus.nBeginTime = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "endTime"))
            tourStatus.nUpdateTime = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "DetectedNum"))
            tourStatus.nDetectedNum = pAttr->UnsignedValue();

        else if (0 == strcmp(pAttr->Name(), "TotalStationNum"))
            tourStatus.nTotalStationNum = pAttr->UnsignedValue();

        else if (0 == strcmp(pAttr->Name(), "status"))
            tourStatus.nStatus = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "statusParam"))
            tourStatus.nStatusParam = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "errCode"))
            tourStatus.nErrCode = pAttr->IntValue();

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}
int UsrTourReportXml::GetAlarmInfo(TsAlarmInfo& alarmInfo)
{
    //文档
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    //站点列表
    if (NULL == m_pAlarmInfoListElement)
        m_pAlarmInfoListElement = m_pTourReportElement->FirstChildElement("AlarmInfoList");

    if (NULL == m_pAlarmInfoListElement)
        return USR_ERR_SYS_NOT_FOUND;

    //站点
    if (NULL == m_pAlarmInfoElement)
        m_pAlarmInfoElement = m_pAlarmInfoListElement->FirstChildElement("AlarmInfo");
    else
        m_pAlarmInfoElement = m_pAlarmInfoElement->NextSiblingElement();

    if (NULL == m_pAlarmInfoElement)
        return USR_ERR_SYS_NOT_FOUND;

    //解析站点
    const tinyxml2::XMLAttribute* pAttr = m_pAlarmInfoElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "robotID"))
            strcpy(alarmInfo.szAlarmID, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "type"))
            alarmInfo.cType = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "alarmLevel"))
            alarmInfo.cAlarmLevel = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "alarmValue"))
            alarmInfo.nAlarmValue = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "alarmTime"))
            alarmInfo.nAlarmTime = pAttr->Int64Value();

        else if (0 == strcmp(pAttr->Name(), "location"))
            alarmInfo.nLocation = pAttr->UnsignedValue();

        else if (0 == strcmp(pAttr->Name(), "pipeGalleryName"))
            strcpy(alarmInfo.sPipeGalleryName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "alarmSource"))
            strcpy(alarmInfo.szAlarmSource, pAttr->Value());

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}

int UsrTourReportXml::GetRoadbaseDvsInfo(TsLevelSensorStatus& levelSensorStatus)
{
    //文档
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    //站点列表
    if (NULL == m_pRoadbaseDvsInfoListElement)
        m_pRoadbaseDvsInfoListElement = m_pTourReportElement->FirstChildElement("RoadbaseDvsInfoList");

    if (NULL == m_pRoadbaseDvsInfoListElement)
        return USR_ERR_SYS_NOT_FOUND;

    //站点
    if (NULL == m_pRoadbaseDvsInfoElement)
        m_pRoadbaseDvsInfoElement = m_pRoadbaseDvsInfoListElement->FirstChildElement("LevelSensor");
    else
        m_pRoadbaseDvsInfoElement = m_pRoadbaseDvsInfoElement->NextSiblingElement();

    if (NULL == m_pRoadbaseDvsInfoElement)
        return USR_ERR_SYS_NOT_FOUND;

    //解析站点
    const tinyxml2::XMLAttribute* pAttr = m_pRoadbaseDvsInfoElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "roadbaseID"))
            levelSensorStatus.roadbase.nRoadbaseID = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "s2eID"))
            levelSensorStatus.roadbase.nS2EID = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "galleryID"))
            levelSensorStatus.roadbase.nGalleryID = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "roadbaseType"))
            levelSensorStatus.roadbase.nRoadbaseType = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "name"))
            strcpy(levelSensorStatus.roadbase.sName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "location"))
            levelSensorStatus.roadbase.nLocation = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "status"))
            levelSensorStatus.roadbase.nStatus = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "detectinValue"))
            levelSensorStatus.nDetectinValue = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "zeroOffset"))
            levelSensorStatus.nZeroOffset = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "detectSec"))
            levelSensorStatus.nDetectSec = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "galleryName"))
            strcpy(levelSensorStatus.szGalleryName, pAttr->Value());

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}

int UsrTourReportXml::GetTourStation(TsTourStation& tourStation)
{
    //文档
    if (NULL == m_pTourReportElement)
        return USR_ERR_SYS_NOT_READY;

    //站点列表
    if (NULL == m_pTourStationListElement)
        m_pTourStationListElement = m_pTourReportElement->FirstChildElement("TourStationList");

    if (NULL == m_pTourStationListElement)
        return USR_ERR_SYS_NOT_FOUND;

    //站点
    if (NULL == m_pTourStationElement)
        m_pTourStationElement = m_pTourStationListElement->FirstChildElement("TourStation");
    else
        m_pTourStationElement = m_pTourStationElement->NextSiblingElement();

    if (NULL == m_pTourStationElement)
        return USR_ERR_SYS_NOT_FOUND;

    //解析站点
    const tinyxml2::XMLAttribute* pAttr = m_pTourStationElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "stationName"))
            strcpy(tourStation.sName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "location"))
            tourStation.nBeginLocation = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "endLocation"))
            tourStation.nEndLocation = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "speed"))
            tourStation.nSpeed = pAttr->IntValue();

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}
int UsrTourReportXml::GetTourAction(TsTourAction& tourAction)
{

    //站点
    if (NULL == m_pTourStationElement)
        return USR_ERR_SYS_NOT_READY;
    //动作
    if (NULL == m_pTourActionElement)
        m_pTourActionElement = m_pTourStationElement->FirstChildElement("TourAction");
    else
        m_pTourActionElement = m_pTourActionElement->NextSiblingElement();

    if (NULL == m_pTourActionElement)
        return USR_ERR_SYS_NOT_FOUND;

    //解析动作
    const tinyxml2::XMLAttribute* pAttr = m_pTourActionElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "mountDvsType"))
            tourAction.cType = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "actionName"))
            strcpy(tourAction.sName, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "detectedDvsType"))
            tourAction.nDetectedDvsType = pAttr->IntValue();

        pAttr = pAttr->Next();
    }

    return USR_SUCCESS;
}
int UsrTourReportXml::GetSample(TsSensorInfo& sensorInfo, uint& sampleSeconds)
{
    //动作
    if (NULL == m_pTourActionElement)
        return USR_ERR_SYS_NOT_READY;

    //采样
    tinyxml2::XMLElement* pSensorInfoElement = m_pTourActionElement->FirstChildElement("SensorInfo");
    if (NULL == pSensorInfoElement)
        return USR_ERR_SYS_NOT_FOUND;

    const tinyxml2::XMLAttribute* pAttr = pSensorInfoElement->FindAttribute("time");
    if (NULL != pAttr)
        sampleSeconds = pAttr->UnsignedValue();

    ParseSensorItem(pSensorInfoElement, "O2", sensorInfo.O2);
    ParseSensorItem(pSensorInfoElement, "CH4", sensorInfo.CH4);
    ParseSensorItem(pSensorInfoElement, "H2S", sensorInfo.H2S);
    ParseSensorItem(pSensorInfoElement, "NH3", sensorInfo.NH3);
    ParseSensorItem(pSensorInfoElement, "temperature", sensorInfo.temperature);
    ParseSensorItem(pSensorInfoElement, "humidity", sensorInfo.humidity);

    return USR_SUCCESS;
}
void UsrTourReportXml::ParseSensorItem(const tinyxml2::XMLElement* parentElement, const char* itemName, TsSensorItem& sensorItem)
{
    sensorItem.enable = false;
    if (NULL == parentElement || NULL == itemName)
        return;

    const tinyxml2::XMLElement* pSensorItemElement = parentElement->FirstChildElement(itemName);
    if (NULL == pSensorItemElement)
        return;

    const tinyxml2::XMLAttribute* pAttrValue = pSensorItemElement->FindAttribute("value");
    const tinyxml2::XMLAttribute* pAttrAnalysis = pSensorItemElement->FindAttribute("analysis");
    sensorItem.enable = true;
    sensorItem.value = pAttrValue->FloatValue();
    sensorItem.analysis = pAttrAnalysis->IntValue();
}
int UsrTourReportXml::GetSample(TsSnapshotPosition& position, TsSnapshotSample* arrSample, int size, int& sampleNum)
{
    //动作
    if (NULL == m_pTourActionElement)
        return USR_ERR_SYS_NOT_READY;

    //抓拍位置
    if (NULL == m_pSnapshotPositionElement)
        m_pSnapshotPositionElement = m_pTourActionElement->FirstChildElement("SnapshotPosition");
    else
        m_pSnapshotPositionElement = m_pSnapshotPositionElement->NextSiblingElement();

    if (NULL == m_pSnapshotPositionElement)
        return USR_ERR_SYS_NOT_FOUND;

    //解析位置
    const tinyxml2::XMLAttribute* pAttr = m_pSnapshotPositionElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "arm1"))
            position.tsArmAngle.arm1 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "arm2"))
            position.tsArmAngle.arm2 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "arm3"))
            position.tsArmAngle.arm3 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "arm4"))
            position.tsArmAngle.arm4 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "arm5"))
            position.tsArmAngle.arm5 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "arm6"))
            position.tsArmAngle.arm6 = pAttr->FloatValue();

        else if (0 == strcmp(pAttr->Name(), "zoom"))
            position.nZoom = pAttr->IntValue();

        else if (0 == strcmp(pAttr->Name(), "thermal"))
            position.cThermal = pAttr->IntValue();

        pAttr = pAttr->Next();
    }

    sampleNum = 0;
    tinyxml2::XMLElement* pSampleElement = m_pSnapshotPositionElement->FirstChildElement("SnapshotSample");
    while (pSampleElement)
    {
        if (sampleNum >= size)
            break;

        TsSnapshotSample* pSample = &arrSample[sampleNum];
        pAttr = pSampleElement->FirstAttribute();
        while (pAttr)
        {
            if (0 == strcmp(pAttr->Name(), "image"))
                strcpy(pSample->sImage, pAttr->Value());

            else if (0 == strcmp(pAttr->Name(), "analysis"))
                strcpy(pSample->sAnalysis, pAttr->Value());

            else if (0 == strcmp(pAttr->Name(), "thermal"))
            {
                pSample->tsThermal.enable = true;
                pSample->tsThermal.value = pAttr->FloatValue();
            }
            else if (0 == strcmp(pAttr->Name(), "thermalAnalysis"))
                pSample->tsThermal.analysis = pAttr->UnsignedValue();

            else if (0 == strcmp(pAttr->Name(), "time"))
                pSample->nSeconds = pAttr->UnsignedValue();

            pAttr = pAttr->Next();
        }

        sampleNum++;
        pSampleElement = pSampleElement->NextSiblingElement();
    }
    //   m_pSnapshotPositionElement = NULL;
    return USR_SUCCESS;
}

int UsrTourReportXml::ModifySnapshotSample(TsSnapshotSample* arrSample, int sampleNum)
{
    //动作
    if (NULL == m_pSnapshotPositionElement)
        return USR_ERR_SYS_NOT_READY;

    m_pSnapshotPositionElement->DeleteChildren();
    InsertSnapshotSampleElement(m_pSnapshotPositionElement, arrSample, sampleNum);
    return USR_SUCCESS;
}

int UsrTourReportXml::GetActionNum(int& actionNum)
{
    //站点
    if (NULL == m_pTourStationElement)
        return USR_ERR_SYS_NOT_READY;
    //动作
    m_pTourActionElement = m_pTourStationElement->FirstChildElement("TourAction");
    while (1)
    {
        if (NULL == m_pTourActionElement)
            return USR_ERR_SYS_NOT_FOUND;
        actionNum++;
        m_pTourActionElement = m_pTourActionElement->NextSiblingElement();
    }
}
