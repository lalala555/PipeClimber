#include "ptzthread.h"
#include "SrodPipeVideoApi.h"
#include "QDebug"

PtzThread::PtzThread()
{

}

void PtzThread::InitPtz()
{

}

void PtzThread::UninitPtz()
{

}

void PtzThread::SlotPtzCmd(stPtzCmd p_CmdType, char* p_Value, int p_Len)
{
    char buf[1024] = {0};
    int len = 0;
    switch(p_CmdType.p_CmdType)
    {
    case CmdType::ENM_CMDTYPE_QUERY:
    {
        m_PtzAttr.set_op(Srod::Device::OP_GET);
        m_PtzAttr.set_type(p_CmdType.p_PtzAttr);
        len = m_PtzAttr.ByteSizeLong();
        m_PtzAttr.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_PtzAttribute(buf, len, buf, &len);
        break;
    }
    case CmdType::ENM_CMDTYPE_SET:
    {
        if(p_Len <= 0)
            return;
        int nRet = SROD_PV_PtzAttribute(p_Value, p_Len, nullptr, 0);
        if(p_Len > 1)
            delete[] p_Value;
        else
            delete p_Value;
        p_Value = nullptr;
        break;
    }
    case CmdType::ENM_CMDTYPE_CTRL:
    {
        Srod::Device::PtzCtrlParam value;
        value.set_type(p_CmdType.p_PtzCtrl);
        for(int i = 0; i < p_Len; i++)
        {
            value.add_params(p_Value[i]);
        }
        len = value.ByteSizeLong();
        value.SerializeToArray(buf, 1024);
        int nRet = SROD_PV_PtzCtrl(buf, len);
        break;
    }
    default:
        return;
    }
}

void PtzThread::SlotUsbPtzCmd(int cmdtype, std::string cmd, int p_Len)
{
    mutex.lock();
    int ret = SROD_PV_UsbPtzCtrl(cmdtype,cmd,18);
    mutex.unlock();
}


