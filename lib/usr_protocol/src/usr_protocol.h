#ifndef _UNS_PROTOCOL_H_
#define _UNS_PROTOCOL_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef USR_C_API
#define USR_C_API  
#endif

    typedef unsigned int uint;
    typedef unsigned short ushort;
    typedef unsigned char uchar;

    /**
    * @brief  机器人运动控制
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  speed    [in]  机器人运行速度
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    * @note   速度值的意义
              = 0  停止
              > 0  前进
              < 0  后退
    */
    USR_C_API int USR_PackageCtrlRobotMotion(uint seq, const char* robotID, short speed, char* cmdBuff, int* cmdLen);

    /**
    * @brief 机器人灯光控制
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  lampID   [in]  灯光编号
    * @param  lamp     [in]  灯光亮度
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    * @note   lamp为0表示关闭，取值越大，灯光越亮
    */
    USR_C_API int USR_PackageSetRobotLamp(uint seq, const char* robotID, ushort lampID, unsigned char lamp, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人避障控制
    * @param  seq           [in]  命令序列号
    * @param  robotID       [in]  机器人ID
    * @param  avoidObstacle [in]  避障开关
    * @param  cmdBuff       [out] 命令输出缓存，由调用者分配
    * @param  cmdLen        [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    * @note   avoidObstacle为 0 表示关闭，1 表示打开
    */
    USR_C_API int USR_PackageSetRobotAvoidObstacle(uint seq, const char* robotID, ushort avoidObstacle, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人驻车控制
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  parking  [in]  驻车控制标记
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotParking(uint seq, const char* robotID, unsigned char parking, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人急停控制
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotScram(uint seq, const char* robotID, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人清错
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotClear(uint seq, const char* robotID, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人充电控制
    * @param  seq        [in]  SDK 句柄
    * @param  chargeCtrl [in]  充电控制参数
    * @param  cmdBuff    [out] 命令输出缓存，由调用者分配
    * @param  cmdLen     [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotCharge(uint seq, const char* robotID, uchar chargeOperation, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人位置校正
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  location [in]  校正的位置
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotReviseLocation(uint seq, const char* robotID, int location, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人云台控制
    * @param  seq       [in]  命令序列号
    * @param  robotID   [in]  机器人ID
    * @param  ptzID     [in]  云台ID
    * @param  ctrlType  [in]  云台控制类型,定义如下
    * @param  ctrlParam [in]  云台控制参数
    * @param  cmdBuff   [out] 命令输出缓存，由调用者分配
    * @param  cmdLen    [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    
    ***** 云台控制类型 *****
    enum TePtzCtrlType
    {
        ENM_PTZ_CTRL_STOP = 0,	//云台停止
        ENM_PTZ_CTRL_LAMP_ON,		//开灯
        ENM_PTZ_CTRL_LAMP_OFF,		//关灯
        ENM_PTZ_CTRL_ZOOM_IN,		//变倍拉近
        ENM_PTZ_CTRL_ZOOM_OUT,		//变倍拉远
        ENM_PTZ_CTRL_FOUCS_NEAR,	//近焦
        ENM_PTZ_CTRL_FOUCS_FAR,		//远焦
        ENM_PTZ_CTRL_FOUCS_AUTO,	//自动聚焦
        ENM_PTZ_CTRL_WIPER_RUN,		//雨刮
        ENM_PTZ_CTRL_DEMIST_RUN,	//除雾
        ENM_PTZ_CTRL_ROTATE_UP,		//向上
        ENM_PTZ_CTRL_ROTATE_DOWN,	//向下
        ENM_PTZ_CTRL_ROTATE_LEFT,	//向左
        ENM_PTZ_CTRL_ROTATE_RIGHT,	//向右
        ENM_PTZ_CTRL_ROTATE_LEFT_UP,	//左上
        ENM_PTZ_CTRL_ROTATE_LEFT_DOWN,	//左下
        ENM_PTZ_CTRL_ROTATE_RIGHT_UP,	//右上
        ENM_PTZ_CTRL_ROTATE_RIGHT_DOWN,	//右下
        ENM_PTZ_CTRL_RESET,			//复位
        ENM_PTZ_CTRL_SET_CENTER,	//设置云台中心

        ENM_PTZ_PRESET_FRONT,       //前
        ENM_PTZ_PRESET_BACK,        //后
        ENM_PTZ_PRESET_LEFT,        //左
        ENM_PTZ_PRESET_RIGHT,       //右
        ENM_PTZ_PRESET_LEFT_FRONT,  //左前
        ENM_PTZ_PRESET_LEFT_BACK,   //左后
        ENM_PTZ_PRESET_RIGHT_FRONT, //右前
        ENM_PTZ_PRESET_RIGHT_BACK,  //右后
        ENM_PTZ_PRESET_DOWN,        //下

        ENM_LIFT_CTRL_RESET,        //升降架复位
        ENM_LIFT_CTRL_STOP,         //升降架停止
        ENM_LIFT_CTRL_UP,           //升降架上升
        ENM_LIFT_CTRL_DOWN          //升降架下降
    };
    */
    USR_C_API int USR_PackageRobotPtzCtrl(uint seq, const char* robotID, ushort ptzID, ushort ctrlType, uint ctrlParam, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人重启
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotRestart(uint seq, const char* robotID, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人返航
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  机器人ID
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotBackhome(uint seq, const char* robotID, char* cmdBuff, int* cmdLen);

    /**
    * @brief  机器人一键定位
    * @param  seq      [in]  命令序列号
    * @param  robotID  [in]  器人ID
    * @param  location [in]  位位置
    * @param  cmdBuff  [out] 命令输出缓存，由调用者分配
    * @param  cmdLen   [out] 命令长度
    * @return 0 表示操作成功，负值表示失败
    */
    USR_C_API int USR_PackageRobotGotoLocation(uint seq, const char* robotID, int location, char* cmdBuff, int* cmdLen);

#ifdef __cplusplus
}
#endif

#endif //_UNS_PROTOCOL_H_