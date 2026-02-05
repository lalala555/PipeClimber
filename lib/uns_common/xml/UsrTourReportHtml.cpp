#include "UsrTourReportHtml.h"
#include "USRError.h"
#include <string>
#include "TcUnsTime.h"
#include "UsrTourReportXml.h"

UsrTourReportHtml::UsrTourReportHtml(void)
    : m_pDocument(NULL)
    , m_pHtmlElement(NULL)
    , m_pBodyElement(NULL)
    , m_pAlarmTBodyElement(NULL)
    , m_pRoadbaseDvsInfoTBodyElement(NULL)
    , m_pStationTBodyElement(NULL)
    , m_pStationTrElement(NULL)
    , m_pStationTd1Element(NULL)
    , m_pStationTd2Element(NULL)
    , m_pStationTd2TableElement(NULL)
    , m_nTourStationNum(0)
    , m_nActionNum(0)
{
}

UsrTourReportHtml::~UsrTourReportHtml(void)
{
    Reset();
}

void UsrTourReportHtml::Reset()
{
    if (NULL != m_pDocument)
    {
        delete m_pDocument;
        m_pDocument = NULL;
    }
    m_pHtmlElement = NULL;
    m_pBodyElement = NULL;
    m_pAlarmTBodyElement = NULL;
    m_pRoadbaseDvsInfoTBodyElement = NULL;
    m_pStationTBodyElement = NULL;
    m_pStationTrElement = NULL;
    m_pStationTd1Element = NULL;
    m_pStationTd2Element = NULL;
    m_pStationTd2TableElement = NULL;
    m_nTourStationNum = 0;
    m_nActionNum = 0;
}

void UsrTourReportHtml::SetTableStyle(tinyxml2::XMLElement* pTableElement)
{
    pTableElement->SetAttribute("style", "font-weight: bold");
    pTableElement->SetAttribute("align", "center");
}
int UsrTourReportHtml::SetTourInfo(const TsTourStatus& tourStatus, const TsTourLine& tourLine)
{
    if (USR_SUCCESS != InitXmlDocument())
        return USR_ERR_SYS_NOT_READY;

    // <h1 align="center">巡检报告</h1>
    tinyxml2::XMLElement* pH1Element = AddChild(m_pBodyElement, "h1", "巡检报告");
    pH1Element->SetAttribute("align", "center");

    // <h2>一、检测信息</h2>
    tinyxml2::XMLElement* pH2Element = AddChild(m_pBodyElement, "h2", "一、巡检概述");

    {
        // <table class = "tbNoThead tbOut tbTitle">
        tinyxml2::XMLElement* pTableElement = AddChild(m_pBodyElement, "table");
        pTableElement->SetAttribute("class", "tbTitle");
        pTableElement->SetAttribute("cellspacing", "0");
        pTableElement->SetAttribute("cellpadding", "0");
        pTableElement->SetAttribute("width", "100%");
        pTableElement->SetAttribute("align", "center");
        //     pTableElement->SetAttribute("hspace", "0");
        tinyxml2::XMLElement* ptbody = AddChild(pTableElement, "tbody");
        {
            tinyxml2::XMLElement* pTrElement = AddChild(ptbody, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "巡检策略");
            SetTableStyle(pTd1Element);
            tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", tourStatus.szTaskName);
            pTd2Element->SetAttribute("align", "center");
            tinyxml2::XMLElement* pTd3Element = AddChild(pTrElement, "td", "巡检路线");
            SetTableStyle(pTd3Element);
            tinyxml2::XMLElement* pTd4Element = AddChild(pTrElement, "td", tourLine.sName);
            pTd4Element->SetAttribute("align", "center");
        }
        {
            tinyxml2::XMLElement* pTrElement = AddChild(ptbody, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "巡检方式");
            SetTableStyle(pTd1Element);
            std::string strTourReport("未知");
            if (ENM_TOUR_TYPE_SCHEDULE == tourStatus.nTourType)
                strTourReport = "计划巡检";
            else if (ENM_TOUR_TYPE_ONCE == tourStatus.nTourType)
                strTourReport = "单次立即巡检";
            else if (ENM_TOUR_TYPE_MANUAL == tourStatus.nTourType)
                strTourReport = "手动巡检";
            else
            {
                char szTmp[32] = { 0 };
                sprintf(szTmp, "%d", tourStatus.nTourType);
                strTourReport += szTmp;
            }
            tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", strTourReport.c_str());
            pTd2Element->SetAttribute("align", "center");
            tinyxml2::XMLElement* pTd3Element = AddChild(pTrElement, "td", "是否启用图像分析");
            SetTableStyle(pTd3Element);
            std::string strIsIntelligentAnalysis("未启用");
            if (tourStatus.bIsIntelligentAnalysis)
                strIsIntelligentAnalysis = "启用";
            tinyxml2::XMLElement* pTd4Element = AddChild(pTrElement, "td", strIsIntelligentAnalysis.c_str());
            pTd4Element->SetAttribute("align", "center");
        }
        {
            tinyxml2::XMLElement* pTrElement = AddChild(ptbody, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "机器人名称");
            SetTableStyle(pTd1Element);
            tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", tourStatus.sRobotName);
            pTd2Element->SetAttribute("align", "center");
            tinyxml2::XMLElement* pTd3Element = AddChild(pTrElement, "td", "机器人ID");
            SetTableStyle(pTd3Element);
            tinyxml2::XMLElement* pTd4Element = AddChild(pTrElement, "td", tourStatus.sRobotID);
            pTd4Element->SetAttribute("align", "center");
        }
        {
            tinyxml2::XMLElement* pTrElement = AddChild(ptbody, "tr");
            tinyxml2::XMLElement* pTd1Element =  AddChild(pTrElement, "td", "检测时间");
            SetTableStyle(pTd1Element);

            char szBeginTime[32] = { 0 };
            char szEndTime[32] = { 0 };
            TcUnsTime::longTime2String(szBeginTime, tourStatus.nBeginTime);
            TcUnsTime::longTime2String(szEndTime, tourStatus.nUpdateTime);
            std::string strTable = std::string(szBeginTime) + " 至 " + std::string(szEndTime);
            tinyxml2::XMLElement* pTdElement = AddChild(pTrElement, "td", strTable.c_str());
            pTdElement->SetAttribute("colspan", "3");
            pTdElement->SetAttribute("align", "center");
        }
    }
    return USR_SUCCESS;
}

tinyxml2::XMLElement* UsrTourReportHtml::AddChild(tinyxml2::XMLElement* parentElement, const char* childName, const char* childValue)
{
    tinyxml2::XMLElement* pElement = m_pDocument->NewElement(childName);
    parentElement->InsertEndChild(pElement);
    if (NULL != childValue)
        pElement->SetText(childValue);

    return pElement;
}

tinyxml2::XMLElement* UsrTourReportHtml::AddChild(tinyxml2::XMLElement* parentElement, const char* childName, int childValue)
{
    char szValue[32] = {0};
    sprintf(szValue, "%d", childValue);
    return AddChild(parentElement, childName, szValue);
}

tinyxml2::XMLElement* UsrTourReportHtml::AddChildFloat(tinyxml2::XMLElement* parentElement, const char* childName, float childValue)
{
    char szValue[32] = { 0 };
    sprintf(szValue, "%.3f", childValue);
    return AddChild(parentElement, childName, szValue);
}

const char* GetAlarmType(uchar alarmType, char* pszAlarmType)
{
    if (ENM_BATTERY_PRIMARY == alarmType)
        sprintf(pszAlarmType, "动力电池");
    else if (ENM_BATTERY_AUXILIARY == alarmType)
        sprintf(pszAlarmType, "辅助电池");
    else if (ENM_O2 == alarmType)
        sprintf(pszAlarmType, "氧气");
    else if (ENM_H2S == alarmType)
        sprintf(pszAlarmType, "硫化氢");
    else if (ENM_CH4 == alarmType)
        sprintf(pszAlarmType, "甲烷");
    else if (ENM_NH3 == alarmType)
        sprintf(pszAlarmType, "氨气");
    else if (ENM_ENVIRONMENT_TEMPERATURE == alarmType)
        sprintf(pszAlarmType, "环境温度");
    else if (ENM_HUMIDITY == alarmType)
        sprintf(pszAlarmType, "湿度");
    else if (ENM_THERMAL_TEMPERATURE == alarmType)
        sprintf(pszAlarmType, "热成像最高温");
    else if (ENM_FOG == alarmType)
        sprintf(pszAlarmType, "烟感");
    else if (ENM_LEVEL_SENSOR == alarmType)
        sprintf(pszAlarmType, "液位传感器");
    else
        sprintf(pszAlarmType, "告警类型:%u", alarmType);

    return pszAlarmType;
}

const char* GetAlarmDetails(uchar alarmType, float alarmValue, char* pszAlarmDetails)
{
    if (ENM_BATTERY_PRIMARY == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.1f%%", "电量", alarmValue);
    else if (ENM_BATTERY_AUXILIARY == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.1f%%", "电量", alarmValue);
    else if (ENM_O2 == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2f%%", "浓度", alarmValue);
    else if (ENM_H2S == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2fPPM", "浓度", alarmValue);
    else if (ENM_CH4 == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2f%LEL", "浓度", alarmValue);
    else if (ENM_NH3 == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2fPPM", "浓度", alarmValue);
    else if (ENM_ENVIRONMENT_TEMPERATURE == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2f℃", "温度", alarmValue);
    else if (ENM_HUMIDITY == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2f%%", "湿度", alarmValue);
    else if (ENM_THERMAL_TEMPERATURE == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.2f℃", "探测温度", alarmValue);
    else if (ENM_FOG == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.0fm", "烟雾", alarmValue);
    else if (ENM_LEVEL_SENSOR == alarmType)
        sprintf(pszAlarmDetails, "%s: %0.3fm", "水位", alarmValue/1000);
    else
        sprintf(pszAlarmDetails, "%s: %0.2f", "值", alarmValue);

    return pszAlarmDetails;
}

const char* GetAlarmLevel(uchar alarmLevel, char* pszAlarmLevel)
{
    if (ENM_EARLY_WARNING == alarmLevel)
        sprintf(pszAlarmLevel, "预警");
    else if (ENM_ALARM == alarmLevel)
        sprintf(pszAlarmLevel, "报警");
    else
        sprintf(pszAlarmLevel, "告警级别:%u", alarmLevel);

    return pszAlarmLevel;
}

int UsrTourReportHtml::AddAlarmInfo(const TsAlarmInfo& alarmInfo)
{
    if (NULL == m_pAlarmTBodyElement)
    {
        // <h2>二、告警记录</h2>
        AddChild(m_pBodyElement, "h2", "二、告警记录");

        tinyxml2::XMLElement* pTableElement = AddChild(m_pBodyElement, "table");
        pTableElement->SetAttribute("class", "tbOut tbAlarm");
        pTableElement->SetAttribute("cellspacing", "0");
        pTableElement->SetAttribute("width", "100%");
        pTableElement->SetAttribute("cellpadding", "2");

        tinyxml2::XMLElement* pHeadElement = AddChild(pTableElement, "thead");
        tinyxml2::XMLElement* pTrElement = AddChild(pHeadElement, "tr");
        tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "类型");
        pTd1Element->SetAttribute("width", "10%");
        pTd1Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", "级别");
        pTd2Element->SetAttribute("width", "10%");
        pTd2Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd3Element = AddChild(pTrElement, "td", "告警时间");
        pTd3Element->SetAttribute("width", "20%");
        pTd3Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd6Element = AddChild(pTrElement, "td", "告警内容");
        pTd6Element->SetAttribute("width", "30%");
        pTd6Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd4Element = AddChild(pTrElement, "td", "所属管线");
        pTd4Element->SetAttribute("width", "20%");
        pTd4Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd5Element = AddChild(pTrElement, "td", "位置 (m)");
        pTd5Element->SetAttribute("width", "10%");
        pTd5Element->SetAttribute("align", "center");

        m_pAlarmTBodyElement = AddChild(pTableElement, "tbody");
    }

    char szTmp[32] = { 0 };
    tinyxml2::XMLElement* pTrElement = AddChild(m_pAlarmTBodyElement, "tr");
    
    //告警类型
    tinyxml2::XMLElement* pTrtd1Element = AddChild(pTrElement, "td", GetAlarmType(alarmInfo.cType, szTmp));
    pTrtd1Element->SetAttribute("align", "center");

    //告警级别
    char szAlarmLevel[32] = { 0 };
    tinyxml2::XMLElement* pTrtd2Element = AddChild(pTrElement, "td", GetAlarmLevel(alarmInfo.cAlarmLevel, szAlarmLevel));
    pTrtd2Element->SetAttribute("align", "center");

    //告警时间
    tinyxml2::XMLElement* pTrtd3Element = AddChild(pTrElement, "td", TcUnsTime::longTime2String(szTmp, alarmInfo.nAlarmTime / 1000));
    pTrtd3Element->SetAttribute("align", "center");

    //告警内容
    char szAlarmDetails[128] = { 0 };
    sprintf(szAlarmDetails, "%s%s", szAlarmLevel, GetAlarmDetails(alarmInfo.cType, alarmInfo.nAlarmValue, szTmp));
    tinyxml2::XMLElement* pTrtd4Element = AddChild(pTrElement, "td", szAlarmDetails);
    pTrtd4Element->SetAttribute("align", "center");

    //所属管线
    tinyxml2::XMLElement* pTrtd5Element = AddChild(pTrElement, "td", alarmInfo.sPipeGalleryName);
    pTrtd5Element->SetAttribute("align", "center");

    //位置
    tinyxml2::XMLElement* pTrtd6Element = AddChildFloat(pTrElement, "td", alarmInfo.nLocation / 1000.0);
    pTrtd6Element->SetAttribute("align", "center");
    return USR_SUCCESS;
}

const char* GetDetectValue(const TsLevelSensorStatus& levelSensorStatus, char* detectValue)
{
    float fDetectinValue = (float)levelSensorStatus.nDetectinValue / 1000;
    if (levelSensorStatus.nDetectinValue <= 0)
        sprintf(detectValue, "水位低于: %0.3f m", fDetectinValue);
    else
        sprintf(detectValue, "水位: %0.3f m", fDetectinValue);

    return detectValue;
}

int UsrTourReportHtml::AddRoadbaseDvsInfo(const TsLevelSensorStatus& levelSensorStatus)
{
    if (NULL == m_pRoadbaseDvsInfoTBodyElement)
    {
        // <h2>三、环境检测记录</h2>
        AddChild(m_pBodyElement, "h2", "三、环境检测记录");

        tinyxml2::XMLElement* pTableElement = AddChild(m_pBodyElement, "table");
        pTableElement->SetAttribute("class", "tbOut tbAlarm");
        pTableElement->SetAttribute("cellspacing", "0");
        pTableElement->SetAttribute("width", "100%");
        pTableElement->SetAttribute("cellpadding", "2");

        tinyxml2::XMLElement* pHeadElement = AddChild(pTableElement, "thead");
        tinyxml2::XMLElement* pTrElement = AddChild(pHeadElement, "tr");
        tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "检测设备");
        pTd1Element->SetAttribute("width", "20%");
        pTd1Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", "检测时间");
        pTd2Element->SetAttribute("width", "20%");
        pTd2Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd3Element = AddChild(pTrElement, "td", "检测结果");
        pTd3Element->SetAttribute("width", "30%");
        pTd3Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd4Element = AddChild(pTrElement, "td", "所属管线");
        pTd4Element->SetAttribute("width", "20%");
        pTd4Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd5Element = AddChild(pTrElement, "td", "位置 (m)");
        pTd5Element->SetAttribute("width", "10%");
        pTd5Element->SetAttribute("align", "center");

        m_pRoadbaseDvsInfoTBodyElement = AddChild(pTableElement, "tbody");
    }

    char szTmp[32] = { 0 };
    tinyxml2::XMLElement* pTrElement = AddChild(m_pRoadbaseDvsInfoTBodyElement, "tr");
    tinyxml2::XMLElement* pTrtd1Element =  AddChild(pTrElement, "td", levelSensorStatus.roadbase.sName);
    pTrtd1Element->SetAttribute("align", "center");
    tinyxml2::XMLElement* pTrtd2Element = AddChild(pTrElement, "td", TcUnsTime::longTime2String(szTmp, levelSensorStatus.nDetectSec));
    pTrtd2Element->SetAttribute("align", "center");
    tinyxml2::XMLElement* pTrtd3Element = AddChild(pTrElement, "td", GetDetectValue(levelSensorStatus, szTmp));
    pTrtd3Element->SetAttribute("align", "center");
    tinyxml2::XMLElement* pTrtd4Element = AddChild(pTrElement, "td", levelSensorStatus.szGalleryName);
    pTrtd4Element->SetAttribute("align", "center");
    tinyxml2::XMLElement* pTrtd5Element = AddChildFloat(pTrElement, "td", levelSensorStatus.roadbase.nLocation / 1000.0);
    pTrtd5Element->SetAttribute("align", "center");
    return USR_SUCCESS;
}

int UsrTourReportHtml::AddStation(const TsTourStation& tourStation)
{
    if (NULL == m_pStationTBodyElement)
    {
        // <h2>一、检测信息</h2>
        AddChild(m_pBodyElement, "h2", "四、站点检测信息");

        tinyxml2::XMLElement* pTableElement = AddChild(m_pBodyElement, "table");
        pTableElement->SetAttribute("class", "tbOut tbStation");
        pTableElement->SetAttribute("cellspacing", "0");
        pTableElement->SetAttribute("width", "100%");
        pTableElement->SetAttribute("cellpadding", "2");

        tinyxml2::XMLElement* pHeadElement = AddChild(pTableElement, "thead");
        tinyxml2::XMLElement* pTrElement = AddChild(pHeadElement, "tr");
        tinyxml2::XMLElement* pTd1Element = AddChild(pTrElement, "td", "站点信息");
        pTd1Element->SetAttribute("width", " 25%");
        pTd1Element->SetAttribute("align", "center");
        tinyxml2::XMLElement* pTd2Element = AddChild(pTrElement, "td", "检测对象");
        pTd2Element->SetAttribute("width", "75%");
        pTd2Element->SetAttribute("align", "center");

        m_pStationTBodyElement = AddChild(pTableElement, "tbody");
    }
    m_pStationTrElement = AddChild(m_pStationTBodyElement, "tr");
    m_pStationTd1Element = AddChild(m_pStationTrElement, "td");
    m_pStationTd2Element = NULL;

    tinyxml2::XMLElement* pTableElement = AddChild(m_pStationTd1Element, "table");

    char szNum[16] = { 0 };
    sprintf(szNum, "%u", ++m_nTourStationNum);
    tinyxml2::XMLElement* pTr1tbleElement = AddChild(pTableElement, "tr");
    tinyxml2::XMLElement* pTd1tr1Element = AddChild(pTr1tbleElement, "td", "序号");
    tinyxml2::XMLElement* pTd2tr1Element = AddChild(pTr1tbleElement, "td", szNum);

    tinyxml2::XMLElement* pTr2tbleElement = AddChild(pTableElement, "tr");
    tinyxml2::XMLElement* pTd1tr2Element = AddChild(pTr2tbleElement, "td", "站点名称");
    tinyxml2::XMLElement* pTd2tr2Element = AddChild(pTr2tbleElement, "td", tourStation.sName);

    char szLocation[16] = { 0 };
    sprintf(szLocation, "%0.2f m", (float)tourStation.nBeginLocation / 1000);
    tinyxml2::XMLElement* pTr3tbleElement = AddChild(pTableElement, "tr");
    tinyxml2::XMLElement* pTd1tr3Element = AddChild(pTr3tbleElement, "td", "站点位置");
    tinyxml2::XMLElement* pTd2tr3Element = AddChild(pTr3tbleElement, "td", szLocation);

    return USR_SUCCESS;
}

void UsrTourReportHtml::AddSensorItemTr(tinyxml2::XMLElement* parentElement, const TsSensorItem& item, const char* name, const char* unit)
{
    if (!item.enable)
        return;

    tinyxml2::XMLElement* pTempTable = AddChild(parentElement, "tr");
    tinyxml2::XMLElement* pTemp = AddChild(pTempTable, "td", name);

    std::string strSensorStatus;
    switch (item.analysis)
    {
        case SENSOR_LOW_ALARM:	//低值报警
            strSensorStatus = "低值报警";
            break;
        case SENSOR_LOW_WARNING:		//低值警告
            strSensorStatus = "低值告警";
            break;
        case SENSOR_NORMAL:				//正常
            strSensorStatus = "正常";
            break;
        case SENSOR_HIGH_WARNING:		//高值警告
            strSensorStatus = "高值警告";
            break;
        case SENSOR_HIGH_ALARM:		//高值报警
            strSensorStatus = "高值报警";
            break;
        default:
            break;
    }
    AddChild(pTempTable, "td", strSensorStatus.c_str());

    char szInfo[64] = {0};
    sprintf(szInfo, "%-2.2f %s", item.value, unit);
    AddChild(pTempTable, "td", szInfo);
}

int UsrTourReportHtml::AddSample(const TsTourAction& tourAction, const TsSensorInfo& sensorInfo, uint sampleSeconds)
{
    if (NULL == m_pStationTd1Element)
        return USR_ERR_SYS_NOT_READY;

    AddChild(m_pStationTd1Element, "br");
    AddChild(m_pStationTd1Element, "h4", "传感器数据");
    TsSensorItem	O2 =  sensorInfo.O2;
    O2.value *= 100;
    TsSensorItem humidity = sensorInfo.humidity;
    humidity.value *= 100;
    tinyxml2::XMLElement* pSensorTable = AddChild(m_pStationTd1Element, "table");
    AddSensorItemTr(pSensorTable, O2, "氧气 ", "%");
    AddSensorItemTr(pSensorTable, sensorInfo.CH4, "甲烷 ", "%LEL");
    AddSensorItemTr(pSensorTable, sensorInfo.H2S, "硫化氢 ", "PPM");
    AddSensorItemTr(pSensorTable, sensorInfo.NH3, "氨气 ", "PPM");
    AddSensorItemTr(pSensorTable, sensorInfo.temperature, "温度 ", "℃");
    AddSensorItemTr(pSensorTable, humidity, "湿度 ", "%");

    return USR_SUCCESS;
}

int UsrTourReportHtml::AddSample(const TsTourAction& tourAction, const TsSnapshotPosition& position, const TsSnapshotSample* arrSample, int sampleNum, const char* imagePath)
{
    if (sampleNum <= 0)
        return USR_SUCCESS;

    if (NULL == m_pStationTd2Element)
    {
        m_pStationTd2Element = AddChild(m_pStationTrElement, "td");
        m_pStationTd2Element->SetAttribute("style", "padding: 0;");
        m_nActionNum = 0;
        m_pStationTd2TableElement = AddChild(m_pStationTd2Element, "table");
    }

    tinyxml2::XMLElement* pTrElement = AddChild(m_pStationTd2TableElement, "tr");
    tinyxml2::XMLElement* pTdElement = AddChild(pTrElement, "td");

    char szActionName[128] = {0};
    sprintf(szActionName, "检测对象(%d):%s", ++m_nActionNum, tourAction.sName);
    AddChild(pTdElement, "h4", szActionName);

    //保存图片
    tinyxml2::XMLElement* pTableElement = AddChild(pTdElement, "table");
    for (int i = 0; i < sampleNum; ++i)
    {
        tinyxml2::XMLElement* pImageTrElement = AddChild(pTableElement, "tr");
        tinyxml2::XMLElement*    pImageTdElement = AddChild(pImageTrElement, "td");

        //保存图片
        tinyxml2::XMLElement* pImageElement = AddChild(pImageTdElement, "img");
        pImageElement->SetAttribute("width", "530");
        //  pImageElement->SetAttribute("height", "159");
        //  pImageElement->SetAttribute("hspace", "20"); //设置html的边界，pdf不启动作用
        char szImage[256] = {0};
        sprintf(szImage, "%s\\%s", imagePath, arrSample[i].sImage);
        //OutputDebugString(szImage);
        //OutputDebugString("\n
        pImageElement->SetAttribute("src", szImage);

        tinyxml2::XMLElement* pImageTableElement = AddChild(pImageTdElement, "table");
        //if (i == sampleNum - 1 && !bLast)
        //   AddChild(pImageTdElement, "hr");
        pImageTableElement->SetAttribute("class", "tbPic");

        {
            tinyxml2::XMLElement* pImageTableTrElement = AddChild(pImageTableElement, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pImageTableTrElement, "td", "检测时间");
            pTd1Element->SetAttribute("style", "font-weight:bold;");
            pTd1Element->SetAttribute("align", "right");

            char szTime[64] = { 0 };
            TcUnsTime::longTime2String(szTime, arrSample[i].nSeconds, "YYYY/MM/DD hh:mm:ss");
            AddChild(pImageTableTrElement, "td", szTime);
        }
        {
            //图片分析结果
            tinyxml2::XMLElement* pImageTableTrElement = AddChild(pImageTableElement, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pImageTableTrElement, "td", "图片分析结果");
            pTd1Element->SetAttribute("style", "font-weight:bold;");
            pTd1Element->SetAttribute("align", "right");
            char szTemp[128] = { 0 };//TODO:污水厂转换
            sprintf(szTemp, "%s", arrSample[i].sAnalysis);
            AddChild(pImageTableTrElement, "td", szTemp);
        }
        if (arrSample[i].tsThermal.enable)
        {
            //热成像最高温
            tinyxml2::XMLElement* pImageTableTrElement = AddChild(pImageTableElement, "tr");
            tinyxml2::XMLElement* pTd1Element = AddChild(pImageTableTrElement, "td", "热成像最高温");
            pTd1Element->SetAttribute("style", "font-weight:bold;");
            pTd1Element->SetAttribute("align", "right");
            std::string strSensorStatus;
            switch (arrSample[i].tsThermal.analysis)
            {
                case SENSOR_LOW_ALARM:	//低值报警
                    strSensorStatus = "低值报警";
                    break;
                case SENSOR_LOW_WARNING:		//低值警告
                    strSensorStatus = "低值告警";
                    break;
                case SENSOR_NORMAL:				//正常
                    strSensorStatus = "正常";
                    break;
                case SENSOR_HIGH_WARNING:		//高值警告
                    strSensorStatus = "高值警告";
                    break;
                case SENSOR_HIGH_ALARM:		//高值报警
                    strSensorStatus = "高值报警";
                    break;
                default:
                    break;
            }

            char szTemp[128] = { 0 };
            sprintf(szTemp, "%.2f℃     %s", arrSample[i].tsThermal.value, strSensorStatus.c_str());
            AddChild(pImageTableTrElement, "td", szTemp);
        }
    }

    return USR_SUCCESS;
}

int UsrTourReportHtml::Save(const char* reportFile)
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

int UsrTourReportHtml::ConvertFromTourReportXml(const char* xmlPath)
{
    //获取抓拍图片的路径
    char szFilePath[1024] = { 0 };

    strcpy(szFilePath, xmlPath);
    char* pPos = strrchr(szFilePath, SPLIT_CHAR);

    if (NULL != pPos)
        pPos[0] = '\0';

    UsrTourReportXml tourReportXml;
    int nRet = tourReportXml.LoadFile(xmlPath);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsTourLine tourLine;
    nRet = tourReportXml.GetTourLine(tourLine);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsTourStatus tourStatus;
    nRet = tourReportXml.GetTourStatus(tourStatus);
    if (USR_SUCCESS != nRet)
        return nRet;

    //一、巡检概述
    nRet = SetTourInfo(tourStatus, tourLine);
    if (USR_SUCCESS != nRet)
        return nRet;

    //二、告警记录
    bool bFind = false;
    TsAlarmInfo alarmInfo;
    do
    {
        UNS_ZERO(alarmInfo);
        nRet = tourReportXml.GetAlarmInfo(alarmInfo);
        if ( USR_SUCCESS != nRet)
            break;

        bFind = true;
        AddAlarmInfo(alarmInfo);
    }
    while (1);

    if (!bFind)
    {
        tinyxml2::XMLElement* pElement = AddChild(m_pBodyElement, "h2", "二、告警记录");
        AddChild(pElement, "span", "无");
    }

    //三、环境检测记录
    bFind = false;
    TsLevelSensorStatus levelSensorStatus;
    do
    {
        UNS_ZERO(levelSensorStatus);
        nRet = tourReportXml.GetRoadbaseDvsInfo(levelSensorStatus);
        if ( USR_SUCCESS != nRet)
            break;

        bFind = true;
        AddRoadbaseDvsInfo(levelSensorStatus);
    }
    while (1);

    if (!bFind)
    {
        tinyxml2::XMLElement* pElement = AddChild(m_pBodyElement, "h2", "三、环境检测记录");
        AddChild(pElement, "span", "无");
    }

    //四、站点检测记录
    TsTourStation tourStation;
    do
    {
        UNS_ZERO(tourStation);
        nRet = tourReportXml.GetTourStation(tourStation);
        if (USR_SUCCESS != nRet)
            break;

        AddStation(tourStation);
        TsTourAction tourAction;
        do
        {
            UNS_ZERO(tourAction);
            nRet = tourReportXml.GetTourAction(tourAction);
            if (USR_SUCCESS != nRet)
                break;

            if (ENM_MOUNT_SENSOR == tourAction.cType)
            {
                TsSensorInfo sensorInfo;
                UNS_ZERO(sensorInfo);
                uint sampleSeconds = 0;
                int nRet = tourReportXml.GetSample(sensorInfo, sampleSeconds);
                if (USR_SUCCESS != nRet)
                    continue;

                AddSample(tourAction, sensorInfo, sampleSeconds);
                continue;
            }
            TsSnapshotPosition snapshotPosition;
            TsSnapshotSample arrSample[3];
            int nNum = 0;
            do
            {
                UNS_ZERO(snapshotPosition);
                UNS_ZERO(arrSample);
                nNum = 0;
                nRet = tourReportXml.GetSample(snapshotPosition, arrSample, 3, nNum);
                if (USR_SUCCESS != nRet)
                    break;

                AddSample(tourAction, snapshotPosition, arrSample, nNum, szFilePath);
            }
            while (1);      //TsSnapshotPosition
        }
        while (1);      //TsTourAction
    }
    while (1);      //TsTourStation
    return USR_SUCCESS;
}

const char* UsrTourReportHtml::Gethtml()
{
    m_pDocument->Print(&m_printer);

    return  m_printer.CStr();
}
int UsrTourReportHtml::InitXmlDocument()
{
    if (NULL != m_pDocument)
        return USR_SUCCESS;

    m_pDocument = new tinyxml2::XMLDocument();
    if (NULL == m_pDocument)
        return USR_ERR_SYS_NOT_READY;
    //m_pDocument->InsertFirstChild(m_pDocument->NewDeclaration(/*"<!DOCTYPE html>"*/));  // 申明 XML 文件头，默认为UTF-8格式
    //创建html节点
    m_pHtmlElement = m_pDocument->NewElement("html");
    m_pHtmlElement->SetAttribute("lang", "en");
    m_pDocument->InsertEndChild(m_pHtmlElement);

    /*
    <head>
    <meta charset = "UTF-8" / >
    <title>巡检报告< / title>
    <link rel = "stylesheet" type = "text/css" href = "index.css" / >
    </head>
    */
    //创建head节点
    tinyxml2::XMLElement* pHeadElement = AddChild(m_pHtmlElement, "head");
    tinyxml2::XMLElement* pMetaElement = AddChild(pHeadElement, "meta");
    pMetaElement->SetAttribute("charset", "GB2312"); //"UTF-8");  //

    AddChild(pHeadElement, "title", "巡检报告");

    tinyxml2::XMLElement* plinkElement = AddChild(pHeadElement, "link");
    plinkElement->SetAttribute("rel", "stylesheet");
    plinkElement->SetAttribute("type", "text/css");
    plinkElement->SetAttribute("href", "index.css");

    m_pBodyElement = AddChild(m_pHtmlElement, "body");
    return USR_SUCCESS;
}

