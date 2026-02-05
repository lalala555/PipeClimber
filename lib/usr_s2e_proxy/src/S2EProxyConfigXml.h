#ifndef _S2E_PROXY_CONFIG_XML_H_
#define _S2E_PROXY_CONFIG_XML_H_

#include "UsrDomain.h"
#include "tinyxml2.h"
#include "TcInetAddr.h"
#include <string>
#include <vector>

class S2EProxyConfigXml
{
public:
    S2EProxyConfigXml(void);
    virtual ~S2EProxyConfigXml(void);

    int LoadFile(const char* configFile);
    void Reset();

    int GetAccess(TcInetAddr& unsAddr, TsLoginInfo& loginInfo, uint& connectIntervalMsc);

private:
    tinyxml2::XMLDocument*   m_pDocument;                   //文档
    tinyxml2::XMLElement*    m_pRootElement;          //根节点
};

#endif  //_S2E_PROXY_CONFIG_XML_H_

