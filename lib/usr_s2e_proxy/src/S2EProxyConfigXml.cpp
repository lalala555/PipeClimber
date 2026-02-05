#include "S2EProxyConfigXml.h"
#include "USRError.h"
S2EProxyConfigXml::S2EProxyConfigXml()
    : m_pDocument(NULL)
    , m_pRootElement(NULL)
{
}

S2EProxyConfigXml::~S2EProxyConfigXml()
{
    Reset();
}

int S2EProxyConfigXml::LoadFile(const char* configFile)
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

    m_pRootElement = m_pDocument->FirstChildElement("S2EProxyConfig");
    if (NULL == m_pRootElement)
    {
        fclose(pf);
        return USR_ERR_SYS_NOT_FOUND;
    }

    fclose(pf);
    return USR_SUCCESS;
}

int S2EProxyConfigXml::GetAccess(TcInetAddr& unsAddr, TsLoginInfo& loginInfo, uint& connectIntervalMsc)
{
    if (NULL == m_pRootElement)
        return USR_ERR_SYS_NOT_READY;

    tinyxml2::XMLElement* pAccessElement = m_pRootElement->FirstChildElement("Access");
    if (NULL == pAccessElement)
        return USR_ERR_SYS_BAD_PARAM;

    tinyxml2::XMLElement* pElement = pAccessElement->FirstChildElement("UnsAddr");
    if (NULL == pElement)
        return USR_ERR_SYS_BAD_PARAM;

    const tinyxml2::XMLAttribute* pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "ip"))
            unsAddr.SetIP(pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "port"))
            unsAddr.SetPORT(pAttr->IntValue());

        pAttr = pAttr->Next();
    }

    pElement = pAccessElement->FirstChildElement("LoginInfo");
    if (NULL == pElement)
        return USR_ERR_SYS_BAD_PARAM;
    pAttr = pElement->FirstAttribute();
    while (pAttr)
    {
        if (0 == strcmp(pAttr->Name(), "user"))
            strcpy(loginInfo.sUser, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "pwd"))
            strcpy(loginInfo.sPwd, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "dvsID"))
            strcpy(loginInfo.sDvsID, pAttr->Value());

        else if (0 == strcmp(pAttr->Name(), "timeoutMsc"))
            loginInfo.nTimeout = pAttr->IntValue();

        pAttr = pAttr->Next();
    }

    pElement = pAccessElement->FirstChildElement("ConnectIntervalMsc");
    if (NULL == pElement)
        return USR_ERR_SYS_BAD_PARAM;
    connectIntervalMsc = pElement->UnsignedText();
    return USR_SUCCESS;
}

void S2EProxyConfigXml::Reset()
{
    if (NULL != m_pDocument)
    {
        delete m_pDocument;
        m_pDocument = NULL;
    }
    m_pRootElement = NULL;
}
