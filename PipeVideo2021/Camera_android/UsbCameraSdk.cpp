#include "UsbCameraSdk.h"
#include "TcpIpConnector.h"
#include "UsbCamera.h"

UsbCamera* m_Camera = nullptr;
long long srod_init_sdk()
{
    m_Camera = new UsbCamera;
	m_Camera->NewTcp();
    return (long long)m_Camera;
}
long long srod_get_sdk()
{
	if(m_Camera != nullptr)
		return (long long)m_Camera;
}

void srod_uninit_sdk(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    m_Camera->uninit();
	m_Camera->DeleteTcp();
    delete m_Camera;
    m_Camera = nullptr;
}
#ifdef WIN32
int srod_connection_open(long long m_CameraHandle, const char* p_ip, const int p_port)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->OpenTcp(p_ip, p_port);
}
void srod_connection_close(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    m_Camera->CloseTcp();
}
SROD_C_API int srod_send_cmd(long long m_CameraHandle, int type, std::string cmd, int p_len)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    if (type == 0)
        return m_Camera->sendCmd(cmd, p_len);
    else
        return m_Camera->sendARCmd(cmd, p_len);
}
#endif

int srod_usb_ctrl1(long long m_CameraHandle, int p_cmd, unsigned int p_id, int* p_value)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    m_Camera->srod_usb_ctrl1(p_cmd, p_id, p_value);
    return 0;
}

std::string srod_usb_exposure(long long m_CameraHandle,  int  p_value)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_exposure(p_value);
}

int srod_usb_getexposure(long long m_CameraHandle, int  p_value)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_getexposure(p_value);
}

int srod_usb_getexposuretype(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_getExposure();
}

std::string srod_usb_focus(long long m_CameraHandle, int  p_value)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_focus( p_value);
}

char * srod_usb_focus1(long long m_CameraHandle, int p_value)
{
	UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
	return m_Camera->srod_usb_focus1(p_value);
}

std::string srod_usb_getfocus(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_getfocus();
}

std::string srod_usb_getfocustype(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_getFocus();
}

std::string srod_usb_switchfocus(long long m_CameraHandle, int state)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_switchfocus(state);
}

char* srod_usb_switchfocus1(long long m_CameraHandle, int state)
{
	UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
	return m_Camera->srod_usb_switchfocus1(state);
}

void srod_usb_switchfocus2(long long m_CameraHandle, int state, char * outbuf)
{
	UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
	return m_Camera->srod_usb_switchfocus2(state,outbuf);
}

std::string srod_usb_switchexposure(long long m_CameraHandle, int state)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_switchexposure(state);
    // return 0;
}

std::string srod_usb_ctrlzoom(long long m_CameraHandle, int state)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_ctrlzoom(state);
    // return 0;
}

std::string srod_usb_getzoom(long long m_CameraHandle)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_getzoom();
    // return 0;
}

SROD_C_API std::string srod_usb_ctrl(long long m_CameraHandle, int p_value, int p_ctrlType)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_ctrl(p_value, p_ctrlType);
}

SROD_C_API std::string srod_usb_get(long long m_CameraHandle, int p_value, int p_ctrlType)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
    return m_Camera->srod_usb_attr(p_value, p_ctrlType);
}

SROD_C_API int srod_usb_ctrlnew(long long m_CameraHandle, int p_value, int p_ctrlType)
{
    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
	return m_Camera->srod_usb_ctrlnew(p_value, p_ctrlType);
}

SROD_C_API int srod_usb_getnew(long long m_CameraHandle, int p_value, int p_ctrlType)
{
	UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
	return m_Camera->srod_usb_attrnew(p_value, p_ctrlType);
}

//int sendT(long long m_CameraHandle, std::string cmd, int size)
//{
//    UsbCamera* m_Camera = (UsbCamera*)m_CameraHandle;
//    return m_Camera->sendCmd(cmd, size);
//}

