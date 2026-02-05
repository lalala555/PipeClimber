#define _CRT_SECURE_NO_DEPRECATE
#include "UsbCamera.h"
#include "TcpIpConnector.h"
#include "videodev2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <cctype>
//#include "../common/proto/SrodError.pb.h"
#pragma pack(1)
int CALLBACK RecvCallback(char* p_RecvData, int p_len, void* p_user)
{
    return 0;
}



UsbCamera::UsbCamera()
{
    // TcUnsSocket::InitWinsock();
}

void UsbCamera::NewTcp()
{
	m_Connector = new TcpIpConnector(1, 1);
}

void UsbCamera::DeleteTcp()
{
	delete m_Connector;
	m_Connector = nullptr;
}

std::string UsbCamera::srod_usb_ctrl(int p_value, int p_ctrlType)
{

    m_Mutex2.lock();
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;
    v4l2_streamparm* Stream_Parm = (v4l2_streamparm*)stCmd.payload;
    v4l2_format* format = (v4l2_format*)stCmd.payload;
    switch (p_ctrlType)
    {
    case 0:
        payload->id = V4L2_CID_FOCUS_AUTO;
        payload->value = p_value;  //1手动聚焦,0手动聚焦
        break;
    case 1:
        payload->id = V4L2_CID_EXPOSURE_AUTO;
        if (p_value)
            payload->value = V4L2_EXPOSURE_MANUAL;  //手动曝光模式
        else
            payload->value = V4L2_EXPOSURE_APERTURE_PRIORITY;  //自动曝光模式
        break;
    case 2://设置聚焦值
        payload->id = V4L2_CID_FOCUS_ABSOLUTE;
        payload->value = p_value;
        break;
    case 3: //设置曝光值
        payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;
        payload->value = p_value;
        break;
    case 4://设置变倍值
        payload->id = V4L2_CID_ZOOM_ABSOLUTE;
        payload->value = p_value;
        break;
    case 5: //设置亮度
        payload->id = V4L2_CID_BRIGHTNESS;
        payload->value = p_value;
        break;
    case 6:
        //设置对比度
        payload->id = V4L2_CID_CONTRAST;
        payload->value = p_value;
        break;
    case 7:
        //设置色度
        payload->id = V4L2_CID_HUE;
        payload->value = p_value;
        break;
    case 8:
        //设置饱和度
        payload->id = V4L2_CID_SATURATION;
        payload->value = p_value;
        break;
    case 9:
        //设置清晰度
        payload->id = V4L2_CID_SHARPNESS;
        payload->value = p_value;
        break;
    case 10:
        //设置伽马值
        payload->id = V4L2_CID_GAMMA;
        payload->value = p_value;
        break;
    case 11:
        //设置白平衡色温
        payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
        payload->value = p_value;
        break;
    case 12:
        //设置帧率
        stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_streamparm);
        Stream_Parm->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

        Stream_Parm->parm.capture.timeperframe.denominator = 30;
        Stream_Parm->parm.capture.timeperframe.numerator = 1;
        stCmd.cmd = VIDIOC_S_PARM;
        break;
    case 13:
        //设置分辨率
        stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_format);
        // struct v4l2_format Format;
        //format

        format->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        //format->test = 0;
        // format->fmt.pix.width = 1600;
        // format->fmt.pix.height = 1200;
        format->fmt.pix.pixelformat = V4L2_PIX_FMT_MJPEG;//V4L2_PIX_FMT_YUYV;
        format->fmt.pix.field = 1;
        stCmd.cmd = VIDIOC_S_FMT;

        // Format.fmt.pix.field = field;
        //io_rel = ioctl(Handle, VIDIOC_S_FMT, &Format);

        break;
    default:
        break;
    }

    char* buff = (char*)&stCmd;
    m_Mutex2.unlock();
    return memToHexString(buff, stCmd.packageLen);
}

std::string UsbCamera::srod_usb_attr(int p_value, int p_ctrlType)
{
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;
    v4l2_streamparm* Stream_Parm = (v4l2_streamparm*)stCmd.payload;
    v4l2_format* format = (v4l2_format*)stCmd.payload;

    switch (p_ctrlType)
    {
    case 0:
        payload->id = V4L2_CID_FOCUS_AUTO;
        break;
    case 1:
        payload->id = V4L2_CID_EXPOSURE_AUTO;
        break;
    case 2://获得聚焦值
        payload->id = V4L2_CID_FOCUS_ABSOLUTE;
        break;
    case 3: //获得曝光值
        payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;
        break;
    case 4://获得变倍值
        payload->id = V4L2_CID_ZOOM_ABSOLUTE;
        break;
    case 5: //获得亮度
        payload->id = V4L2_CID_BRIGHTNESS;
        break;
    case 6:
        //获得对比度
        payload->id = V4L2_CID_CONTRAST;
        break;
    case 7:
        //获得色度
        payload->id = V4L2_CID_HUE;
        break;
    case 8:
        //获得饱和度
        payload->id = V4L2_CID_SATURATION;
        break;
    case 9:
        //获得清晰度
        payload->id = V4L2_CID_SHARPNESS;
        break;
    case 10:
        //获得伽马值
        payload->id = V4L2_CID_GAMMA;
        break;
    case 11:
        //获得白平衡色温
        payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
        break;
    case 12:
        //获得帧率
        stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_streamparm);
        Stream_Parm->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

        Stream_Parm->parm.capture.timeperframe.denominator = 0;
        Stream_Parm->parm.capture.timeperframe.numerator = 0;
        stCmd.cmd = VIDIOC_G_PARM;

        //struct v4l2_format Format;
        //memset(&Format, 0, sizeof(struct v4l2_format));
        //Format.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        //Format.fmt.pix.


        //struct v4l2_format
        //{
        //    enum v4l2_buf_type type;   // Camera，则用户必须填写：V4L2_BUF_TYPE_VIDEO_CAPTURE
        //    union
        //    {
        //        struct v4l2_pix_format pix;    // used by video capture and output devices
        //        struct v4l2_window win;
        //        struct v4l2_vbi_format vbi;
        //        struct v4l2_sliced_vbi_format sliced;
        //        __u8 raw_data[200];
        //    } fmt;
        // };


        //struct v4l2_pix_format
        //{
        //    __u32 width;    //Image width in pixels.
        //    __u32 height;   // Image Height in pixels.
        //    __u32 pixelformat;  // Image格式，最常见的有：V4L2_PIX_FMT_YYUV
        //    enum v4l2_field field; //是否逐行扫描，是否隔行扫描. Sam通常采用V4L2_FIELD_NONE，逐行放置数据 (注1)
        //    __u32 bytesperline; //每行的byte数
        //    __u32 sizeimage;     //总共的byte数，bytesperline * height
        //    enum v4l2_colorspace colorspace;  //This information supplements the pixelformat and must be set by the driver
        //    __u32 priv;
        //};
        break;
    case 13:
        //获得分辨率
        //struct v4l2_format
        //{
        //    enum v4l2_buf_type type;
        //    union
        //    {
        //        struct v4l2_pix_format          pix;     /* V4L2_BUF_TYPE_VIDEO_CAPTURE */
        //        struct v4l2_pix_format_mplane   pix_mp;  /* V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE */
        //        struct v4l2_window              win;     /* V4L2_BUF_TYPE_VIDEO_OVERLAY */
        //        struct v4l2_vbi_format          vbi;     /* V4L2_BUF_TYPE_VBI_CAPTURE */
        //        struct v4l2_sliced_vbi_format   sliced;  /* V4L2_BUF_TYPE_SLICED_VBI_CAPTURE */
        //        __u8    raw_data[200];                   /* user-defined */
        //    } fmt;
        //} Format;

        printf("【**********************获取当前格式信息：****************************】\n");
        format->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        stCmd.cmd = VIDIOC_G_FMT;
        /*  printf(">>:  %d * %d\n", Format.fmt.pix.width, Format.fmt.pix.height);
          printf("pix.pixelformat:%c%c%c%c\n", \
        		 Format.fmt.pix.pixelformat & 0xFF, \
        		 (Format.fmt.pix.pixelformat >> 8) & 0xFF, \
        		 (Format.fmt.pix.pixelformat >> 16) & 0xFF, \
        		 (Format.fmt.pix.pixelformat >> 24) & 0xFF);
          printf("\n");*/
        break;

    default:
        break;
    }
    payload->value = p_value;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

int UsbCamera::srod_usb_ctrlnew(int p_value, int p_ctrlType)
{
	//初始化命令，传入命令
	uint8_t p_cmd[18] = { 0 };
	protocol_ctrl(p_cmd, p_value, p_ctrlType);
	return sendCmdnew(p_cmd, 18);
}

int UsbCamera::srod_usb_attrnew(int p_value, int p_ctrlType)
{
	//std::lock_guard<std::mutex> locker(m_Mutex);
	uint8_t p_cmd[18] = { 0 };
	protocol_attr(p_cmd, p_value, p_ctrlType);
	std::string aa = memToHexString(p_cmd, 18);
	std::string bb = aa;
	return sendARCmdnew(p_cmd, 18);
	
}

void UsbCamera::protocol_ctrl(uint8_t * pmd, int p_value, int p_ctrlType)
{
	StructCmd stCmd;
	memset(&stCmd, 0, sizeof(stCmd));
	char* pCmd = (char*)&stCmd;
	pCmd[0] = 0xAD;
	pCmd[1] = 0xBA;
	stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
	stCmd.cmd = VIDIOC_S_CTRL;
	v4l2_control* payload = (v4l2_control*)stCmd.payload;
	v4l2_streamparm* Stream_Parm = (v4l2_streamparm*)stCmd.payload;
	v4l2_format* format = (v4l2_format*)stCmd.payload;
	switch (p_ctrlType)
	{
	case 0:
		payload->id = V4L2_CID_FOCUS_AUTO;
		payload->value = p_value;  //1自动聚焦,0手动聚焦
		break;
	case 1:
		payload->id = V4L2_CID_EXPOSURE_AUTO;
		if (p_value)
			payload->value = V4L2_EXPOSURE_MANUAL;  //手动曝光模式
		else
			payload->value = V4L2_EXPOSURE_APERTURE_PRIORITY;  //自动曝光模式
		break;
	case 2://设置聚焦值
		payload->id = V4L2_CID_FOCUS_ABSOLUTE;
		payload->value = p_value;
		break;
	case 3: //设置曝光值
		payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;
		payload->value = p_value;
		break;
	case 4://设置变倍值
		payload->id = V4L2_CID_ZOOM_ABSOLUTE;
		payload->value = p_value;
		break;
	case 5: //设置亮度
		payload->id = V4L2_CID_BRIGHTNESS;
		payload->value = p_value;
		break;
	case 6:
		//设置对比度
		payload->id = V4L2_CID_CONTRAST;
		payload->value = p_value;
		break;
	case 7:
		//设置色度
		payload->id = V4L2_CID_HUE;
		payload->value = p_value;
		break;
	case 8:
		//设置饱和度
		payload->id = V4L2_CID_SATURATION;
		payload->value = p_value;
		break;
	case 9:
		//设置清晰度
		payload->id = V4L2_CID_SHARPNESS;
		payload->value = p_value;
		break;
	case 10:
		//设置伽马值
		payload->id = V4L2_CID_GAMMA;
		payload->value = p_value;
		break;
	case 11:
		//设置白平衡色温
		payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
		payload->value = p_value;
		break;
	case 12:
		//设置帧率
		stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_streamparm);
		Stream_Parm->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

		Stream_Parm->parm.capture.timeperframe.denominator = 30;
		Stream_Parm->parm.capture.timeperframe.numerator = 1;
		stCmd.cmd = VIDIOC_S_PARM;
		break;
	case 13:
		//设置分辨率
		stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_format);
		// struct v4l2_format Format;
		//format

		format->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
		//format->test = 0;
		// format->fmt.pix.width = 1600;
		// format->fmt.pix.height = 1200;
		format->fmt.pix.pixelformat = V4L2_PIX_FMT_MJPEG;//V4L2_PIX_FMT_YUYV;
		format->fmt.pix.field = 1;
		stCmd.cmd = VIDIOC_S_FMT;

		// Format.fmt.pix.field = field;
		//io_rel = ioctl(Handle, VIDIOC_S_FMT, &Format);

		break;
	default:
		break;
	}
	memcpy(pmd, &stCmd, stCmd.packageLen);
}

void UsbCamera::protocol_attr(uint8_t * pmd, int p_value, int p_ctrlType)
{
	StructCmd stCmd;
	memset(&stCmd, 0, sizeof(stCmd));
	char* pCmd = (char*)&stCmd;
	pCmd[0] = 0xAD;
	pCmd[1] = 0xBA;
	stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
	stCmd.cmd = VIDIOC_G_CTRL;
	v4l2_control* payload = (v4l2_control*)stCmd.payload;
	v4l2_streamparm* Stream_Parm = (v4l2_streamparm*)stCmd.payload;
	v4l2_format* format = (v4l2_format*)stCmd.payload;

	switch (p_ctrlType)
	{
	case 0:
		payload->id = V4L2_CID_FOCUS_AUTO;
		break;
	case 1:
		payload->id = V4L2_CID_EXPOSURE_AUTO;
		break;
	case 2://获得聚焦值
		payload->id = V4L2_CID_FOCUS_ABSOLUTE;
		break;
	case 3: //获得曝光值
		payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;
		break;
	case 4://获得变倍值
		payload->id = V4L2_CID_ZOOM_ABSOLUTE;
		break;
	case 5: //获得亮度
		payload->id = V4L2_CID_BRIGHTNESS;
		break;
	case 6:
		//获得对比度
		payload->id = V4L2_CID_CONTRAST;
		break;
	case 7:
		//获得色度
		payload->id = V4L2_CID_HUE;
		break;
	case 8:
		//获得饱和度
		payload->id = V4L2_CID_SATURATION;
		break;
	case 9:
		//获得清晰度
		payload->id = V4L2_CID_SHARPNESS;
		break;
	case 10:
		//获得伽马值
		payload->id = V4L2_CID_GAMMA;
		break;
	case 11:
		//获得白平衡色温
		payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
		break;
	case 12:
		//获得帧率
		stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_streamparm);
		Stream_Parm->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

		Stream_Parm->parm.capture.timeperframe.denominator = 0;
		Stream_Parm->parm.capture.timeperframe.numerator = 0;
		stCmd.cmd = VIDIOC_G_PARM;

		
		break;
	case 13:
		
		printf("【**********************获取当前格式信息：****************************】\n");
		format->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
		stCmd.cmd = VIDIOC_G_FMT;
		
		break;

	default:
		break;
	}
	payload->value = p_value;
	memcpy(pmd, &stCmd, stCmd.packageLen);
}

int UsbCamera::sendCmdnew(uint8_t * pmd, int size)
{
	//m_Mutex1.lock();
	if (!m_Connector)
		return -1;
	int nRet = m_Connector->Send(pmd, size);
	if (nRet < 0)
	{
		m_Connector->Open("192.168.16.251",9999);
		int nRet = m_Connector->Send(pmd, size);
		if (nRet < 0)
		{
			m_Connector->Open("192.168.16.251", 9999);
			int nRet = m_Connector->Send(pmd,size);
			return nRet;
		}
	}
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
	//m_Mutex.unlock();
	Srod::Error::SROD_ERR_SUCCESS;
}

int UsbCamera::sendARCmdnew(uint8_t * pmd, int size)
{
	//m_Mutex1.lock();
	int nRet = m_Connector->Send(pmd, size);
	//接收传回的消息
	uint8_t srcCmd[128] = { 0 };
	int RecvLen = 128;
	int p_Timeout = 300;
	memset(srcCmd, 0, 128);
	
	int nRet1 = m_Connector->Recv(srcCmd, RecvLen, p_Timeout);
	std::string aa = memToHexString(srcCmd, 36);
	if (nRet1 < 0)
	{
		//m_Mutex1.unlock();
		return Srod::Error::SROD_ERR_FAILED;
	}

	//PrintMemory(buff, stCmd.packageLen);
	unsigned short* magic = (unsigned short*)srcCmd;
	unsigned int*   packageLen = (unsigned int*)(srcCmd + 2);
	unsigned int*   cmd1 = (unsigned int*)(srcCmd + 2 + 4);
	unsigned char*  payload1 = (unsigned char*)(srcCmd + 2 + 4 + 4);
	v4l2_control* ctl = (v4l2_control*)payload1;
	std::this_thread::sleep_for(std::chrono::milliseconds(10));
	//m_Mutex1.unlock();
	return ctl->value;
}

//
#ifdef WIN32
int UsbCamera::OpenTcp(const char* p_ip, const int p_port)
{
   
    return m_Connector->Open(p_ip, p_port);
    //m_Connector->SetRecvCallback(RecvCallback, this);
}

int UsbCamera::CloseTcp()
{
    m_Connector->Close();
	
    return 0;
}
#endif

int UsbCamera::uninit()
{
    return 0;
}

int UsbCamera::srod_usb_ctrl1(int p_cmd, unsigned int p_id, int* p_value)
{
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    //p_cmd ==1 set,else get
    stCmd.cmd = p_cmd == 1 ? VIDIOC_S_CTRL : VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;
    //payload->value = (signed int)&p_value;
    switch (p_id)
    {
    case 0:
        //设置亮度
        payload->id = V4L2_CID_BRIGHTNESS;
        payload->value = (signed int) * p_value;
        break;
    case 1:
        //设置对比度
        payload->id = V4L2_CID_CONTRAST;
        break;
    case 2:
        //设置色度
        payload->id = V4L2_CID_HUE;
        break;
    case 3:
        //设置饱和度
        payload->id = V4L2_CID_SATURATION;
        break;
    case 4:
        //设置清晰度
        payload->id = V4L2_CID_SHARPNESS;
        break;
    case 5:
        //设置伽马值
        payload->id = V4L2_CID_GAMMA;
        break;
    case 6:
        //设置白平衡色温
        payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
        break;
    default:
        break;
    }
    //payload->id = V4L2_CID_FOCUS_AUTO;
    payload->value = (signed int) * p_value;

    PrintMemory(&stCmd, stCmd.packageLen);
    printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
    //发送消息,set
    //暂时屏蔽
    //char* buff = (char*)&stCmd;
    //int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    ////get
    //if (p_cmd != 1)
    //{
    //    //接收传回的消息
    //    uint8_t* p_RecvData;
    //    int p_Len;
    //    int p_Timeout;
    //    int nRet = m_Connector->Recv(p_RecvData, p_Len, p_Timeout);
    //    if (nRet < 0)
    //        return Srod::Error::SROD_ERR_FAILED;

    //    //PrintMemory(buff, stCmd.packageLen);
    //    unsigned short* magic = (unsigned short*)p_RecvData;
    //    unsigned int*   packageLen = (unsigned int*)(p_RecvData + 2);
    //    unsigned int*   cmd = (unsigned int*)(p_RecvData + 2 + 4);
    //    unsigned char*  payload1 = (unsigned char*)(p_RecvData + 2 + 4 + 4);
    //    v4l2_control* ctl = (v4l2_control*)payload1;
    //    *p_value = ctl->value;
    //}
    return Srod::Error::SROD_ERR_SUCCESS;
}

std::string UsbCamera::srod_usb_exposure(int p_value)
{
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //设置曝光等级
    payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;
    payload->value = p_value;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

int UsbCamera::srod_usb_getexposure(int  p_value)
{
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    char* buff = (char*)&stCmd;

    ////设置曝光等级
    //payload->id = V4L2_CID_EXPOSURE_ABSOLUTE;

    ////payload->value = (signed int)*p_value;
    ////char * buff = (char*)&stCmd;
    //int nRet1 = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    //if (nRet1 < 0)
    //    return Srod::Error::SROD_ERR_FAILED;
    ////get

    ////接收传回的消息
    //uint8_t* p_RecvData;
    //int p_Len;
    //int p_Timeout;
    //int nRet = m_Connector->Recv(p_RecvData, p_Len, p_Timeout);
    //if (nRet < 0)
    //    return Srod::Error::SROD_ERR_FAILED;

    ////PrintMemory(buff, stCmd.packageLen);
    //unsigned short* magic = (unsigned short*)p_RecvData;
    //unsigned int*   packageLen = (unsigned int*)(p_RecvData + 2);
    //unsigned int*   cmd = (unsigned int*)(p_RecvData + 2 + 4);
    //unsigned char*  payload1 = (unsigned char*)(p_RecvData + 2 + 4 + 4);
    //v4l2_control* ctl = (v4l2_control*)payload1;
    //return  ctl->value;
    return 0;
}

std::string UsbCamera::srod_usb_getfocus()
{
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //设置聚焦等级
    payload->id = V4L2_CID_FOCUS_ABSOLUTE;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

std::string UsbCamera::srod_usb_focus( int p_value)
{
    printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //设置聚焦等级
    payload->id = V4L2_CID_FOCUS_ABSOLUTE;
    payload->value = p_value;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

char * UsbCamera::srod_usb_focus1(int p_value)
{
	printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
	StructCmd stCmd;
	memset(&stCmd, 0, sizeof(stCmd));
	char* pCmd = (char*)&stCmd;
	pCmd[0] = 0xAD;
	pCmd[1] = 0xBA;
	stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
	stCmd.cmd = VIDIOC_S_CTRL;
	v4l2_control* payload = (v4l2_control*)stCmd.payload;

	//设置聚焦等级
	payload->id = V4L2_CID_FOCUS_ABSOLUTE;
	payload->value = p_value;
	char* buff = (char*)&stCmd;
	return buff;
}

std::string UsbCamera::srod_usb_switchfocus(int state)
{
    printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //首先判断是自动聚焦还是手动聚焦
    if (state)
    {
        payload->id = V4L2_CID_FOCUS_AUTO;
        payload->value = 0;  //手动聚焦
        PrintMemory(&stCmd, stCmd.packageLen);
        printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
        char* buff = (char*)&stCmd;
        return memToHexString(buff, stCmd.packageLen);
        /*int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
        */
    }
    else
    {
        //如果是自动聚焦
        payload->id = V4L2_CID_FOCUS_AUTO;
        payload->value = 1;
        PrintMemory(&stCmd, stCmd.packageLen);
        printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
        char* buff = (char*)&stCmd;
        return memToHexString(buff, stCmd.packageLen);
        /*int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
        */
    }
}

char* UsbCamera::srod_usb_switchfocus1(int state)
{
	printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
	StructCmd stCmd;
	memset(&stCmd, 0, sizeof(stCmd));
	char* pCmd = (char*)&stCmd;
	pCmd[0] = 0xAD;
	pCmd[1] = 0xBA;
	stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
	stCmd.cmd = VIDIOC_S_CTRL;
	v4l2_control* payload = (v4l2_control*)stCmd.payload;

	//首先判断是自动聚焦还是手动聚焦
	if (state)
	{
		payload->id = V4L2_CID_FOCUS_AUTO;
		payload->value = 0;  //手动聚焦
		PrintMemory(&stCmd, stCmd.packageLen);
		printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
		char * buff = new char[18];
		memcpy(buff, &stCmd, stCmd.packageLen);
		//char* buff = (char*)&stCmd;
		return buff;
		/*int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
		*/
	}
	else
	{
		//如果是自动聚焦
		payload->id = V4L2_CID_FOCUS_AUTO;
		payload->value = 1;
		PrintMemory(&stCmd, stCmd.packageLen);
		printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
		char * buff = new char[18];
		memcpy(buff, &stCmd, stCmd.packageLen);
		//char* buff = (char*)&stCmd;
		return buff;
		/*int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
		*/
	}
}

void UsbCamera::srod_usb_switchfocus2(int state, char * outbuf)
{
	printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
	StructCmd stCmd;
	memset(&stCmd, 0, sizeof(stCmd));
	char* pCmd = (char*)&stCmd;
	pCmd[0] = 0xAD;
	pCmd[1] = 0xBA;
	stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
	stCmd.cmd = VIDIOC_S_CTRL;
	v4l2_control* payload = (v4l2_control*)stCmd.payload;

	//首先判断是自动聚焦还是手动聚焦
	if (state)
	{
		payload->id = V4L2_CID_FOCUS_AUTO;
		payload->value = 0;  //手动聚焦
		PrintMemory(&stCmd, stCmd.packageLen);
		printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
		memcpy(outbuf, &stCmd, stCmd.packageLen);
	}
	else
	{
		//如果是自动聚焦
		payload->id = V4L2_CID_FOCUS_AUTO;
		payload->value = 1;
		PrintMemory(&stCmd, stCmd.packageLen);
		printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
		memcpy(outbuf, &stCmd, stCmd.packageLen);
	}
}

std::string UsbCamera::srod_usb_switchexposure(int state)
{
    printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //首先判断是自动曝光还是手动曝光
    if (state)
    {
        payload->id = V4L2_CID_EXPOSURE_AUTO;
        payload->value = V4L2_EXPOSURE_MANUAL;  //手动曝光模式
        PrintMemory(&stCmd, stCmd.packageLen);
        printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
        char* buff = (char*)&stCmd;
        return memToHexString(buff, stCmd.packageLen);
    }
    else
    {
        //如果是自动曝光
        payload->id = V4L2_CID_EXPOSURE_AUTO;
        payload->value = V4L2_EXPOSURE_APERTURE_PRIORITY;  //自动曝光模式
        PrintMemory(&stCmd, stCmd.packageLen);
        printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
        char* buff = (char*)&stCmd;
        return memToHexString(buff, stCmd.packageLen);
    }

}

int UsbCamera::srod_getExposure()
{
    //得到此时的曝光模式
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;
    payload->id = V4L2_CID_EXPOSURE_AUTO;
    char* buff = (char*)&stCmd;
    // return memToHexString(buff, stCmd.packageLen);

    //int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    //if (nRet < 0)
    //{
    //    printf("%s line %d, srod_usb_focus \n", __FUNCTION__, __LINE__);
    //    return nRet;
    //}

    ////接收传回的消息
    //uint8_t* p_RecvData = nullptr;
    //int p_Len = 0;
    //int p_Timeout = 0;
    //int nRe1t = m_Connector->Recv(p_RecvData, p_Len, p_Timeout);
    //if (nRe1t < 0)
    //    return nRet;

    //unsigned short* magic = (unsigned short*)p_RecvData;
    //unsigned int*   packageLen = (unsigned int*)(p_RecvData + 2);
    //unsigned int*   cmd = (unsigned int*)(p_RecvData + 2 + 4);
    //unsigned char*  payload1 = (unsigned char*)(p_RecvData + 2 + 4 + 4);
    //v4l2_control* ctl = (v4l2_control*)payload1;
    //return ctl->value;
    return 0;
}

std::string UsbCamera::srod_getFocus()
{
    //得到此时的聚焦模式
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;
    payload->id = V4L2_CID_FOCUS_AUTO;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

int UsbCamera::srod_usb_whitebalance(int* p_value)
{
    //StructCmd stCmd;
    //memset(&stCmd, 0, sizeof(stCmd));
    //char* pCmd = (char*)&stCmd;
    //pCmd[0] = 0xAD;
    //pCmd[1] = 0xBA;
    //stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    //stCmd.cmd = VIDIOC_S_CTRL;
    //v4l2_control* payload = (v4l2_control*)stCmd.payload;

    ////设置白平衡值
    //payload->id = V4L2_CID_WHITE_BALANCE_TEMPERATURE;
    //payload->value = (signed int) * p_value;
    //char* buff = (char*)&stCmd;
    //int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    //if (nRet < 0)
    //    return Srod::Error::SROD_ERR_FAILED;
    return Srod::Error::SROD_ERR_SUCCESS;

}

int UsbCamera::srod_usb_switchbalance(int state)
{
    //printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    //StructCmd stCmd;
    //memset(&stCmd, 0, sizeof(stCmd));
    //char* pCmd = (char*)&stCmd;
    //pCmd[0] = 0xAD;
    //pCmd[1] = 0xBA;
    //stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    //stCmd.cmd = VIDIOC_S_CTRL;
    //v4l2_control* payload = (v4l2_control*)stCmd.payload;

    ////首先判断是自动白平衡还是手动白平衡
    //if (state)
    //{
    //    payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
    //    payload->value = 0;  //手动白平衡
    //    PrintMemory(&stCmd, stCmd.packageLen);
    //    printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
    //    char* buff = (char*)&stCmd;
    //    int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    //    if (nRet < 0)
    //    {
    //        printf("%s line %d, srod_usb_focus \n", __FUNCTION__, __LINE__);
    //        return nRet;
    //    }

    //}
    //else
    //{
    //    //如果是自动白平衡
    //    payload->id = V4L2_CID_AUTO_WHITE_BALANCE;
    //    payload->value = 1;
    //    PrintMemory(&stCmd, stCmd.packageLen);
    //    printf("%x %x %x %x\n", stCmd.magic, stCmd.packageLen, stCmd.cmd, payload->id);
    //    char* buff = (char*)&stCmd;
    //    int nRet = m_Connector->Send((uint8_t*)buff, stCmd.packageLen);
    //    if (nRet < 0)
    //    {
    //        printf("%s line %d, srod_usb_focus \n", __FUNCTION__, __LINE__);
    //        return nRet;
    //    }
    //}

    return Srod::Error::SROD_ERR_SUCCESS;
}

std::string UsbCamera::srod_usb_ctrlzoom(int p_value)
{
    printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_S_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //设置变倍等级
    payload->id = V4L2_CID_ZOOM_ABSOLUTE;
    payload->value = p_value;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);
}

std::string UsbCamera::srod_usb_getzoom()
{
    printf("%s line %d, srod_usb_focus start success\n", __FUNCTION__, __LINE__);
    StructCmd stCmd;
    memset(&stCmd, 0, sizeof(stCmd));
    char* pCmd = (char*)&stCmd;
    pCmd[0] = 0xAD;
    pCmd[1] = 0xBA;
    stCmd.packageLen = sizeof(unsigned short) + sizeof(int) + sizeof(int) + sizeof(v4l2_control);
    stCmd.cmd = VIDIOC_G_CTRL;
    v4l2_control* payload = (v4l2_control*)stCmd.payload;

    //设置变倍等级

    payload->id = V4L2_CID_ZOOM_ABSOLUTE;
    char* buff = (char*)&stCmd;
    return memToHexString(buff, stCmd.packageLen);

}

int UsbCamera::srod_usb_frame(int p_isAuto, int p_cmd, unsigned int p_id, int* p_value)
{
    struct v4l2_streamparm Stream_Parm;
    memset(&Stream_Parm, 0, sizeof(struct v4l2_streamparm));
    /*Stream_Parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    Stream_Parm.parm.capture.timeperframe.denominator = Denominator;;
    Stream_Parm.parm.capture.timeperframe.numerator = Numerator;*/
    return 0;
}

void UsbCamera::PrintMemory(const void* src, unsigned int len)
{
    std::string str = memToHexString(src, len);
    std::transform(str.begin(), str.end(), str.begin(), [](char& c)
    {
        return std::toupper(c);
    });

    printf("%s\n", str.c_str());
}

std::string UsbCamera::memToHexString(const void* p_src, unsigned int len)
{
    const unsigned char* src = (const unsigned char*)p_src;
    std::string str;
    for (int i = 0; i < len; ++i)
    {
        char sz[4] = { 0 };
        sprintf(sz, "%02x ", (unsigned char)src[i]);
        str += sz;
    }
    return str;
}

#ifdef WIN32
int UsbCamera::sendCmd(std::string cmd, int size)
{
    m_Mutex.lock();
    uint8_t p_cmd[18] = { 0 };
    //去掉空格
    cmd.erase(std::remove_if(cmd.begin(), cmd.end(), [](char c)
    {
        return (c == ' ');
    }), cmd.end());

    //std::string转为uint8_t*
    for (int i = 0; i < 18; ++i)
    {
        char sz[1] = { 0 };
        std::string tmp = cmd.substr(2 * i, 2);
        int m = 0;

        for (int j = 0; j < 2; j++)
        {
            if (tmp[j] >= '0' && tmp[j] <= '9')
                m = m * 16 + tmp[j] - '0';
            else
                m = m * 16 + tmp[j] - 'a' + 10;
        }
        p_cmd[i] = m;
    }

    int nRet = m_Connector->Send(p_cmd, size);
    if (nRet < 0)
    {
        m_Connector = new TcpIpConnector(1, 1);
        int nRet = m_Connector->Send((uint8_t*)cmd.data(), 18);
        if (nRet < 0)
        {
            m_Connector = new TcpIpConnector(1, 1);
            int nRet = m_Connector->Send((uint8_t*)cmd.data(), 18);
            m_Mutex.unlock();
            return nRet;
        }
    }
    m_Mutex.unlock();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    return 0;
}

int UsbCamera::sendARCmd(std::string cmd, int size)
{
    m_Mutex1.lock();
    uint8_t p_cmd[18] = { 0 };
    //去掉空格
    cmd.erase(std::remove_if(cmd.begin(), cmd.end(), [](char c)
    {
        return (c == ' ');
    }), cmd.end());

    //std::string转为uint8_t*
    for (int i = 0; i < 18; ++i)
    {
        char sz[1] = { 0 };
        std::string tmp = cmd.substr(2 * i, 2);
        int m = 0;

        for (int j = 0; j < 2; j++)
        {
            if (tmp[j] >= '0' && tmp[j] <= '9')
                m = m * 16 + tmp[j] - '0';
            else
                m = m * 16 + tmp[j] - 'a' + 10;
        }
        p_cmd[i] = m;
    }

    int nRet = m_Connector->Send(p_cmd, size);
    //接收传回的消息
    uint8_t srcCmd[128] = { 0 };
    int RecvLen = 128;
    int p_Timeout = 300;
    memset(srcCmd, 0, 128);
    int nRet1 = m_Connector->Recv(srcCmd, RecvLen, p_Timeout);
    if (nRet1 < 0)
    {
        m_Mutex1.unlock();
        return Srod::Error::SROD_ERR_FAILED;
    }

    //PrintMemory(buff, stCmd.packageLen);
    unsigned short* magic = (unsigned short*)srcCmd;
    unsigned int*   packageLen = (unsigned int*)(srcCmd + 2);
    unsigned int*   cmd1 = (unsigned int*)(srcCmd + 2 + 4);
    unsigned char*  payload1 = (unsigned char*)(srcCmd + 2 + 4 + 4);
    v4l2_control* ctl = (v4l2_control*)payload1;
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    m_Mutex1.unlock();
    return ctl->value;
}
#endif

