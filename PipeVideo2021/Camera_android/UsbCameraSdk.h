#ifndef _USBCAMERASDK_H_
#define _USBCAMERASDK_H_
#include "UsbCamera.h"

//#include "videodev2.h
#ifndef WIN32
    #include "jni.h"
#endif

#ifndef SROD_C_API
    #ifdef WIN32
        #define SROD_C_API  extern "C" __declspec(dllexport)

    #else
        #define SROD_C_API extern "C"
    #endif // WIN32
#endif

#define V4L2_CID_BRIGHTNESS V4L2_CID_BRIGHTNESS
#define V4L2_CID_CONTRAST V4L2_CID_CONTRAST
#define V4L2_CID_HUE V4L2_CID_HUE
#define V4L2_CID_SATURATION V4L2_CID_SATURATION
#define V4L2_CID_SHARPNESS V4L2_CID_SHARPNESS
#define V4L2_CID_GAMMA V4L2_CID_GAMMA
#define V4L2_CID_AUTO_WHITE_BALANCE V4L2_CID_AUTO_WHITE_BALANCE

/**
* @brief   初始化sdk
* @param   debug [in] 启用debug调试，默认不开启
* @return  sdk句柄
* @warning 必调接口，在其他接口之前
*/
SROD_C_API long long srod_init_sdk();


/**
* @brief   获得句柄，以免多次初始化
* @param   debug [in] 启用debug调试，默认不开启
* @return  sdk句柄
* @warning 必调接口，在其他接口之前
*/
SROD_C_API long long srod_get_sdk();

/**
* @brief   反初始化sdk
* @param   usrHandle [in out] sdk句柄指针
* @note    接口中释放sdk分配的资源，句柄指针将置 0
* @warning 必调接口，释放资源
*/
SROD_C_API void srod_uninit_sdk(long long m_CameraHandle);

#ifdef WIN32
    //打开网络连接
    SROD_C_API int srod_connection_open(long long m_CameraHandle, const char* p_ip, const int p_port);

    //关闭网络连接
    SROD_C_API void srod_connection_close(long long m_CameraHandle);

    //发送指令
    SROD_C_API int srod_send_cmd(long long m_CameraHandle, int type, std::string cmd, int p_len);
#endif
//设置参数控制，p_cmd:1 set 其他 get ; p_id:按照不同的参数设置 ; p_value:值
SROD_C_API int srod_usb_ctrl1(long long m_CameraHandle, int p_cmd, unsigned int p_id, int* p_value);

//曝光控制
SROD_C_API std::string srod_usb_exposure(long long m_CameraHandle,  int  p_value);

//获取曝光值
SROD_C_API int srod_usb_getexposure(long long m_CameraHandle, int  p_value);

//获取曝光模式
SROD_C_API int srod_usb_getexposuretype(long long m_CameraHandle);

//聚焦控制
SROD_C_API std::string srod_usb_focus(long long m_CameraHandle, int  p_value);

SROD_C_API char* srod_usb_focus1(long long m_CameraHandle, int  p_value);

//获取聚焦值
SROD_C_API std::string srod_usb_getfocus(long long m_CameraHandle);

//获取聚焦模式
SROD_C_API std::string srod_usb_getfocustype(long long m_CameraHandle);

//切换自动聚焦  state：1 手动 其他 自动
SROD_C_API std::string srod_usb_switchfocus(long long m_CameraHandle, int state);

//c++使用
SROD_C_API char* srod_usb_switchfocus1(long long m_CameraHandle, int state);

//c++使用优化
SROD_C_API void srod_usb_switchfocus2(long long m_CameraHandle, int state,char* outbuf);

//切换自动曝光  state：1 手动 其他 自动
SROD_C_API std::string srod_usb_switchexposure(long long m_CameraHandle, int state);

//控制变倍
SROD_C_API std::string srod_usb_ctrlzoom(long long m_CameraHandle, int state);

//获得变倍系数
SROD_C_API std::string srod_usb_getzoom(long long m_CameraHandle);

//set类型的指令
SROD_C_API std::string srod_usb_ctrl(long long m_CameraHandle, int p_value, int p_ctrlType);
//get类型的指令
SROD_C_API std::string srod_usb_get(long long m_CameraHandle, int p_value, int p_ctrlType);
//
//SROD_C_API int sendT(long long m_CameraHandle, std::string cmd, int size);










//20251114新增接口，优化传参问题,控制指令
SROD_C_API int srod_usb_ctrlnew(long long m_CameraHandle, int p_value, int p_ctrlType);

//20251114新增接口，优化传参问题,查询指令
SROD_C_API int srod_usb_getnew(long long m_CameraHandle, int p_value, int p_ctrlType);
#ifndef WIN32
//初始化SDK,返回句柄
SROD_C_API JNIEXPORT jlong  JNICALL
Java_com_srod_usbcamera_initSDK(JNIEnv* env, jobject thiz)
{
    return srod_init_sdk();
}

//反初始化SDK
SROD_C_API JNIEXPORT void  JNICALL
Java_com_srod_usbcamera_uninitsdk(JNIEnv* env, jobject thiz, long long m_CameraHandle)
{
    srod_uninit_sdk(m_CameraHandle);
}

////打开网络连接
//SROD_C_API JNIEXPORT jint  JNICALL
//Java_com_srod_usbcamera_connectionopen(JNIEnv* env, jobject thiz, jlong m_CameraHandle, jstring p_ip, const jint p_port)
//{
//    const char* str = (*env).GetStringUTFChars(p_ip, 0);// GetStringUTFChars(env, p_ip, 0);
//    return srod_connection_open(m_CameraHandle, str, p_port);
//}
//
////关闭网络连接
//SROD_C_API JNIEXPORT void  JNICALL
//Java_com_srod_usbcamera_connectionclose(JNIEnv* env, jobject thiz, long long m_CameraHandle)
//{
//    return srod_connection_close(m_CameraHandle);
//}

//设置参数控制，p_cmd:1 set 其他 get ; p_id:按照不同的参数设置 ; p_value:值
SROD_C_API JNIEXPORT jint  JNICALL
Java_com_srod_usbcamera_usbctrl(JNIEnv* env, jobject thiz, jlong m_CameraHandle, jint p_cmd,  jint p_id, jint &p_value)
{
    int* aa = &p_value;
    return srod_usb_ctrl1(m_CameraHandle, p_cmd, p_id, aa);
}

//曝光控制
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbexposure(JNIEnv* env, jobject thiz, jlong m_CameraHandle,  jint p_value)
{
    int  aa = p_value;
    std::string value = srod_usb_exposure(m_CameraHandle, aa);
    return env->NewStringUTF(value.c_str());
}

//获得曝光值
SROD_C_API JNIEXPORT jint  JNICALL
Java_com_srod_usbcamera_getusbexposure(JNIEnv* env, jobject thiz, jlong m_CameraHandle, jint p_value)
{
    int  aa = p_value;
    return srod_usb_getexposure(m_CameraHandle, aa);
}

//获得曝光曝光模式 1:手动， 0：自动
SROD_C_API JNIEXPORT jint  JNICALL
Java_com_srod_usbcamera_getexposuretype(JNIEnv* env, jobject thiz, jlong m_CameraHandle)
{
    return srod_usb_getexposuretype(m_CameraHandle);
}

//聚焦控制
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbFocus(JNIEnv* env, jobject thiz, jlong m_CameraHandle,  jint p_value)
{
    int aa = p_value;
    std::string value = srod_usb_focus(m_CameraHandle, aa);
    return env->NewStringUTF(value.c_str());
}

//获得聚焦值
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_getusbfocus(JNIEnv* env, jobject thiz, jlong m_CameraHandle)
{
    //int * aa = &p_value;
    std::string value = srod_usb_getfocus(m_CameraHandle);
    return env->NewStringUTF(value.c_str());
}

//获得聚焦模式 0:手动， 1：自动
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_getfocustype(JNIEnv* env, jobject thiz, jlong m_CameraHandle)
{
    std::string value = srod_usb_getfocustype(m_CameraHandle);
    return env->NewStringUTF(value.c_str());
}

//切换自动聚焦  state：1 手动 其他 自动
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbSwitchFocus(JNIEnv* env,  jobject thiz, jlong m_CameraHandle, jint state)
{
    std::string value = srod_usb_switchfocus(m_CameraHandle, state);
    return env->NewStringUTF(value.c_str());
    //return env->NewStringUTF(aa);
}

//切换自动曝光  state：1 手动 其他 自动
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbSwitchexposure(JNIEnv* env, jobject thiz, jlong m_CameraHandle, jint state)
{
    std::string aa = srod_usb_switchexposure(m_CameraHandle, state);
    return env->NewStringUTF(aa.c_str());
}//这个用来导出给Java使用

//设置变倍
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbCtrlZoom(JNIEnv* env, jobject thiz, jlong m_CameraHandle, jint state)
{
    std::string aa = srod_usb_ctrlzoom(m_CameraHandle, state);
    return env->NewStringUTF(aa.c_str());
}//这个用来导出给Java使用

//获得变倍系数
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbGetZoom(JNIEnv* env, jobject thiz, jlong m_CameraHandle)
{
    std::string aa = srod_usb_getzoom(m_CameraHandle);
    return env->NewStringUTF(aa.c_str());
}//这个用来导出给Java使用

//设置类型的指令
//m_CameraHandle 句柄
//p_value    设置的具体值
//p_ctrlType 枚举类型
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbCtrl(JNIEnv* env, jobject thiz, jlong m_CameraHandle, int p_value, int p_ctrlType)
{
    std::string aa = srod_usb_ctrl(m_CameraHandle, p_value, p_ctrlType);
    return env->NewStringUTF(aa.c_str());
}//这个用来导出给Java使用

//获取类型的指令
//m_CameraHandle 句柄
//p_value    默认传0
//p_ctrlType 枚举类型
SROD_C_API JNIEXPORT jstring  JNICALL
Java_com_srod_usbcamera_usbGet(JNIEnv* env, jobject thiz, jlong m_CameraHandle, int p_value, int p_ctrlType)
{
    std::string aa = srod_usb_get(m_CameraHandle, p_value, p_ctrlType);
    return env->NewStringUTF(aa.c_str());
}//这个用来导出给Java使用
#endif
#endif //_USBCAMERASDK_H_
