#ifndef _USR_TOUR_REPORT_HTML_H_
#define _USR_TOUR_REPORT_HTML_H_

#include "UsrDomain.h"
#include "tinyxml2.h"

class UsrTourReportHtml
{
public:
    UsrTourReportHtml(void);
    virtual ~UsrTourReportHtml(void);

    void Reset();

public:    //组装过程
    int SetTourInfo(const TsTourStatus& tourStatus, const TsTourLine& tourLine);

    int AddAlarmInfo(const TsAlarmInfo& alarmInfo);

    int AddRoadbaseDvsInfo(const TsLevelSensorStatus& levelSensorStatus);

    int AddStation(const TsTourStation& tourStation);

    //一个 TourAction 下最多只有一个记录 SensorInfo
    int AddSample(const TsTourAction& tourAction, const TsSensorInfo& sensorInfo, uint sampleSeconds);

    //一个 TourAction 下最多有两个 SnapshotPosition（双视云台），每个位置最多支持 3 张 TsSnapshotSample 采样
    int AddSample(const TsTourAction& tourAction, const TsSnapshotPosition& position, const TsSnapshotSample* arrSample, int sampleNum, const char* imagePath);

    int Save(const char* reportFile);
    const char*  Gethtml();

    int ConvertFromTourReportXml(const char* xmlPath);

private:
    int InitXmlDocument();
    tinyxml2::XMLElement* AddChild(tinyxml2::XMLElement* parentElement, const char* childName, const char* childValue = NULL);
    tinyxml2::XMLElement* AddChild(tinyxml2::XMLElement* parentElement, const char* childName, int childValue);
    tinyxml2::XMLElement* AddChildFloat(tinyxml2::XMLElement* parentElement, const char* childName, float childValue);
    void AddSensorItemTr(tinyxml2::XMLElement* parentElement, const TsSensorItem& item, const char* name, const char* unit);
    void SetTableStyle(tinyxml2::XMLElement* pTableElement);
private:
    UsrTourReportHtml(const UsrTourReportHtml& p_objUsrTourReportHtml);
    UsrTourReportHtml& operator=(const UsrTourReportHtml& p_objUsrTourReportHtml);

private:
    tinyxml2::XMLDocument*   m_pDocument;               //文档
    tinyxml2::XMLElement*    m_pHtmlElement;            //根节点
    tinyxml2::XMLElement*    m_pBodyElement;            //htmlBody

    tinyxml2::XMLElement*    m_pAlarmTBodyElement;    //告警 Table body

    tinyxml2::XMLElement*    m_pRoadbaseDvsInfoTBodyElement;    //路基设备 Table body

    tinyxml2::XMLElement*    m_pStationTBodyElement;    //Station Table body
    tinyxml2::XMLElement*    m_pStationTrElement;	    //一个站点一行 tr
    tinyxml2::XMLElement*    m_pStationTd1Element;	    //站点第一列  td
    tinyxml2::XMLElement*    m_pStationTd2Element;	    //站点第二列  td
    tinyxml2::XMLElement*    m_pStationTd2TableElement; //站点第二列的表（一列）
    // tinyxml2::XMLElement*    m_pImageTdElement;          //图片Td
    tinyxml2::XMLPrinter     m_printer;

    uint					 m_nTourStationNum;
    uint					 m_nActionNum;
};

#endif //_USR_TOUR_REPORT_HTML_H_
