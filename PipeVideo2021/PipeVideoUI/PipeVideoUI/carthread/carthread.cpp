#include "carthread.h"
#include "SrodPipeVideoApi.h"
#include <QDebug>
#include "PBSerializer.h"

CarThread::CarThread()
{

}

void CarThread::SlotCarCmd(stCarCmd p_CmdType, char *p_Value, int p_Len)
{
    char buf[1024] = {0};
    int len = 0;
    switch(p_CmdType.p_CmdType)
    {
    case CmdType::ENM_CMDTYPE_QUERY:
    {
        m_CarAttr.set_op(Srod::Device::OP_GET);
        m_CarAttr.set_type(p_CmdType.p_CarAttr);
        len = m_CarAttr.ByteSizeLong();
        m_CarAttr.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_CarAttribute(buf, len, buf, &len);
        break;
    }
    case CmdType::ENM_CMDTYPE_SET:
    {
        if(p_Len <= 0)
            return;
        int nRet = SROD_PV_CarAttribute(p_Value, p_Len, nullptr, 0);
        if(p_Len > 1)
            delete[] p_Value;
        else
            delete p_Value;
        break;
    }
    case CmdType::ENM_CMDTYPE_CTRL:
    {
        Srod::Device::CarCtrlParam value;
        value.set_type(p_CmdType.p_CarCtrl);
        for(int i = 0; i < p_Len; i++)
        {
            value.add_params(p_Value[i]);
        }
        len = value.ByteSizeLong();
        value.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_CarCtrl(buf, len);
        break;
    }
    default:
        return;
    }
}
