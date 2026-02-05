#pragma once
#ifndef _RECORDXML_H_
#define _RECORDXML_H_

#include "tinyxml2.h"

typedef unsigned short ushort;
typedef unsigned int   uint;

class RecordXML
{
public:
    RecordXML(void);
    virtual ~RecordXML(void);

public:    //解析过程
    int LoadFile(const char* configFile);
    int Save(const char* configFile);
    void Reset();
    //void SetFaultConfigXml();
public:    //组装过程
    int GetEncordType(ushort& codec);
    int GetEnableQSV(bool& qsvflag);
    int GetGopSzie(ushort& gop);
    int GetFrameRate(ushort& rate);
    int GetQuality(ushort& quality);
    int GetQMinQMax(ushort& qmin, ushort& qmax);

private:
    int InitXmlDocument();

private:
    RecordXML(const RecordXML& p_objMockConfigXml);
    //RecordXML& operator=(const RecordXML& p_objMockConfigXml);

private:
    tinyxml2::XMLDocument*   m_pDocument;                   //文档
    tinyxml2::XMLElement*    m_pMockConfigElement;          //根节点
};

#endif //_MOCKCONFIGXML_H_
