#ifndef _USR_TOUR_REPORT_XML_H_
#define _USR_TOUR_REPORT_XML_H_

#include "UsrDomain.h"
#include "tinyxml2.h"

class UsrTourReportXml
{
public:
    UsrTourReportXml(void);
    virtual ~UsrTourReportXml(void);

    void Reset();

public:    //组装过程
    int SetTourTask(const TsTourTask& tourTask);
    int SetTourLine(const TsTourLine& tourLine);
    int UnpdateTourStatus(const TsTourStatus& tourStatus);
    int AddAlarmInfo(const TsAlarmInfo& alarmInfo);
    int AddRoadbaseDvsInfo(const TsLevelSensorStatus& levelSensorStatus);
    int AddTourStation(const TsTourStation& tourStation);
    int AddTourAction(const TsTourAction& tourAction);

    //一个 TourAction 下最多只有一个记录 SensorInfo
    int AddSample(const TsSensorInfo& sensorInfo, uint sampleSeconds);

    //一个 TourAction 下最多有两个 SnapshotPosition（双视云台），每个位置最多支持 3 张 TsSnapshotSample 采样
    int AddSample(const TsSnapshotPosition& position, const TsSnapshotSample* arrSample, int sampleNum);
    int Save(const char* reportFile);

private:
    int InitXmlDocument();
    void InsertSensorItem(const char* itemName, const TsSensorItem& sensorItem, tinyxml2::XMLElement* parentElement);
    void ParseSensorItem(const tinyxml2::XMLElement* parentElement, const char* itemName, TsSensorItem& sensorItem);
    int InsertSnapshotSampleElement(tinyxml2::XMLElement* snapshotPositionElement, const TsSnapshotSample* arrSample, int sampleNum);


public:    //解析过程
    int LoadFile(const char* reportFile);
    int GetTourTask(TsTourTask& tourTask);
    int GetTourLine(TsTourLine& tourLine);
    int GetTourStatus(TsTourStatus& tourStatus);

    //循环获取，直到 USR_ERR_SYS_NOT_FOUND
    int GetAlarmInfo(TsAlarmInfo& alarmInfo);

    int GetRoadbaseDvsInfo(TsLevelSensorStatus& levelSensorStatus);

    //循环获取，直到 USR_ERR_SYS_NOT_FOUND
    int GetTourStation(TsTourStation& tourStation);

    //在 TourStation 下循环获取，直到 USR_ERR_SYS_NOT_FOUND
    int GetTourAction(TsTourAction& tourAction);

    //一个 TourAction 下最多只有一个记录 SensorInfo
    int GetSample(TsSensorInfo& sensorInfo, uint& sampleSeconds);

    //一个 TourAction 下最多有两个 SnapshotPosition（双视云台），每个位置最多支持 3 张 TsSnapshotSample 采样
    int GetSample(TsSnapshotPosition& position, TsSnapshotSample* arrSample, int size, int& sampleNum);
    int ModifySnapshotSample(TsSnapshotSample* arrSample, int sampleNum);

    int GetActionNum(int& actionNum);

private:
    UsrTourReportXml(const UsrTourReportXml& p_objUsrTourReportXml);
    UsrTourReportXml& operator=(const UsrTourReportXml& p_objUsrTourReportXml);

private:
    tinyxml2::XMLDocument*   m_pDocument;                   //文档
    tinyxml2::XMLElement*    m_pTourReportElement;          //根节点
    tinyxml2::XMLElement*    m_pTourStatusElement;          //状态节点
    tinyxml2::XMLElement*    m_pAlarmInfoListElement;       //报警列表
    tinyxml2::XMLElement*    m_pAlarmInfoElement;           //报警节点
    tinyxml2::XMLElement*    m_pRoadbaseDvsInfoListElement; //路基设备列表
    tinyxml2::XMLElement*    m_pRoadbaseDvsInfoElement;     //路基设备信息
    tinyxml2::XMLElement*    m_pTourStationListElement;     //站点列表
    tinyxml2::XMLElement*    m_pTourStationElement;         //站点节点
    tinyxml2::XMLElement*    m_pTourActionElement;          //动作节点
    tinyxml2::XMLElement*    m_pSnapshotPositionElement;    //抓拍位置节点
};

#endif //_USR_TOUR_REPORT_XML_H_
