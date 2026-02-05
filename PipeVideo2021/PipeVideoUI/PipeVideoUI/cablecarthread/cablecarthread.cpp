#include "cablecarthread.h"
#include "SrodPipeVideoApi.h"
#include "QDebug"
#include "PBSerializer.h"

CableCarThread::CableCarThread()
{
    InitCableCar();
}

CableCarThread::~CableCarThread()
{
    UninitCableCar();
}

void CableCarThread::InitCableCar()
{

}

void CableCarThread::UninitCableCar()
{

}

void CableCarThread::SlotCableCarCmd(stCableCarCmd p_CmdType, char* p_Value, int p_Len)
{
    char buf[1024] = {0};
    int len = 0;
    switch(p_CmdType.p_CmdType)
    {
    case CmdType::ENM_CMDTYPE_QUERY:
    {
        m_CableCarAttr.set_op(Srod::Device::OP_GET);
        m_CableCarAttr.set_type(p_CmdType.p_CableCarAttr);
        len = m_CableCarAttr.ByteSizeLong();
        m_CableCarAttr.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_CableCarAttribute(buf, len, buf, &len);
        break;
    }
    case CmdType::ENM_CMDTYPE_SET:
    {
        if(p_Len <= 0)
            return;
        int nRet = SROD_PV_CableCarAttribute(p_Value, p_Len, nullptr, 0);
        if(p_Len > 1)
            delete[] p_Value;
        else
            delete p_Value;
        break;
    }
    case CmdType::ENM_CMDTYPE_CTRL:
    {
        Srod::Device::CableCarCtrlParam value;
        value.set_type(p_CmdType.p_CableCarCtrl);
        for(int i = 0; i < p_Len; i++)
        {
            value.add_params(p_Value[i]);
        }
        len = value.ByteSizeLong();
        value.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_CableCarCtrl(buf, len);
        break;
    }
    default:
        return;
    }
}

void CableCarThread::StopCableCarThread()
{
    return;
}
