#pragma once
#include <thread>
//#include "../common/socket/TcUnsSocket.h"
#ifdef WIN32
    #include "TcpIpConnector.h"
#endif
#include <mutex>
//#pragma comment(lib, "WS2_32")

/**********************************************************************/
//此处用于控制文件编译字节对齐，拷贝时两行注释间内容需一起拷贝，
//结束处的“恢复默认对齐状态”部分也要一起拷贝，否则win32下pragma pack入栈出栈不匹配
#ifndef WIN32
    #ifndef _PACKED_1_
        #define _PACKED_1_ __attribute__((packed, aligned(1)))    // for gcc
    #endif
#else
    #pragma pack(push, 1)

    #ifndef _PACKED_1_
        #define _PACKED_1_
    #endif
#endif

enum UsbCtrlType
{
    ctrl_switchfocus = 0, //切换聚焦状态
    ctrl_switchexposure,  //切换曝光状态
    ctrl_setfocus,        //设置聚焦值
    ctrl_setexposure,     //设置曝光值
    ctrl_setzoom,         //设置变倍值
    ctrl_setbrightness,   //设置亮度
    ctrl_setcontrast,     //设置对比度
    ctrl_sethue,           //设置色度
    ctrl_setsaturation,   //设置饱和度
    ctrl_setsharpness,     //设置清晰度
    ctrl_setgamma,         //设置伽马值
    ctrl_setwhitebalance,   //设置白平衡色温
    ctrl_settimeperframe,   //设置帧率
    ctrl_setresolution,   //设置分辨率
};

enum UsbAttrType
{
    attr_getfocusstate = 0, //获得当前聚焦状态
    attr_getexposurestate,  //获得当前曝光状态
    attr_getfocus,        //获得聚焦值
    attr_getexposure,     //获得曝光值
    attr_getzoom,         //获得变倍值
    attr_getbrightness,   //获得亮度
    attr_getcontrast,     //获得对比度
    attr_gethue,          //获得色度
    attr_getsaturation,   //获得饱和度
    attr_getsharpness,    //获得清晰度
    attr_getgamma,        //获得伽马值
    attr_getwhitebalance, //获得白平衡色温
    attr_timeperframen,  //获得帧率
    attr_getresolution,  //获得分辨率

};

struct StructCmd
{
    unsigned short magic;
    unsigned int    packageLen;
    unsigned int    cmd;
    unsigned char   payload[512];
} _PACKED_1_;

class UsbCamera
{
public:
    UsbCamera();
	void NewTcp();
	void DeleteTcp();
    //控制指令
    std::string srod_usb_ctrl(int p_value, int p_ctrlType);
    //获得属性指令（需另外解析）
    std::string srod_usb_attr(int p_value, int p_ctrlType);


	int srod_usb_ctrlnew(int p_value, int p_ctrlType);

	int srod_usb_attrnew(int p_value, int p_ctrlType);

	void protocol_ctrl(uint8_t *pmd, int p_value, int p_ctrlType);

	void protocol_attr(uint8_t *pmd, int p_value, int p_ctrlType);

	//发送命令new
	int sendCmdnew(uint8_t *pmd, int size);

	//发送命令并解析new
	int sendARCmdnew(uint8_t *pmd, int size);




#ifdef WIN32
    int OpenTcp(const char* p_ip, const int p_port);
    int CloseTcp();
#endif
    int uninit();
    //参数控制（亮度、白平衡、色调、对比度、饱和度、清晰度、伽玛，均有该结构控制）
    int srod_usb_ctrl1(int p_cmd, unsigned int p_id, int* p_value);
    //曝光控制
    std::string srod_usb_exposure(int  p_value);
    //获得曝光值
    int srod_usb_getexposure(int p_value);
    //聚焦控制
    std::string srod_usb_focus(int p_value);
	//聚焦控制(c++版本)
	char* srod_usb_focus1(int p_value);

    //获得聚焦值
    std::string srod_usb_getfocus();

    //自动聚焦切换
    std::string srod_usb_switchfocus(int state);

	//自动聚焦切换(c++版本)
	char* srod_usb_switchfocus1(int state);

	//自动聚焦切换(c++版本优化)
	void  srod_usb_switchfocus2(int state,char* outbuf);

    //自动曝光切换
    std::string srod_usb_switchexposure(int state);

    //得到当前的曝光模式
    int srod_getExposure();
    //得到当前的聚焦模式
    std::string srod_getFocus();
    //白平衡调节
    int srod_usb_whitebalance(int* p_value);

    //自动白平衡切换
    int srod_usb_switchbalance(int state);

    //变倍控制
    std::string srod_usb_ctrlzoom(int p_value);

    //获得变倍系数
    std::string srod_usb_getzoom();


    //设置帧数
    int srod_usb_frame(int p_isAuto, int p_cmd, unsigned int p_id, int* p_value);
    void PrintMemory(const void* src, unsigned int len);
    std::string memToHexString(const void* p_src, unsigned int len);
	
#ifdef WIN32
    //发送命令
    int sendCmd(std::string cmd, int size);

    //发送并解锁命令
    int sendARCmd(std::string cmd, int size);
#endif
    /*int Send(uint8_t* p_CmdIn, int p_len);
    int Recv(uint8_t* p_CmdOut, int p_Len, int p_TimeoutMsc);
    int Reconnect(int p_TimeoutMsc);
    void Disconnect();
    void SetRecvCallback(lpRecvCallback p_cbFunc, void* p_user);*/

    //private:
    /*void RecvThread();
    void StartRecv();
    void StopRecv();
    void ReconnectFunc();*/

private:
#ifdef WIN32
    TcpIpConnector* m_Connector;

#endif
    std::mutex      m_Mutex;
    std::mutex      m_Mutex1;
    std::mutex      m_Mutex2;

    /*TcUnsSocket     m_Socket;
    char            m_RecvData[1024];
    std::mutex      m_Mutex;
    std::string     m_IP;
    int             m_nPort;

    std::thread*    m_Thread;
    std::thread*    m_ReconnectThread;

    lpRecvCallback m_RecvCallback;
    void* m_User;*/
};
