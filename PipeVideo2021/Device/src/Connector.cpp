#include "Connector.h"

Connector::Connector()
    : m_RecvCallback(nullptr)
    , m_User(nullptr)
{

}

void Connector::SetRecvCallback(lpRecvCallback p_cbFunc, void* p_user)
{
    m_RecvCallback = p_cbFunc;
    m_User = p_user;
}
