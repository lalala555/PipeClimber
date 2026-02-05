// DeviceTest.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "SrodDeviceApi.h"
#include "PBSerializer.h"
#include "SrodCallBackType.pb.h"
#include "SrodError.pb.h"
#include "SrodDeviceDefine.pb.h"
#include "SrodCallback.h"
#include "Timer.h"
#include "SrodPipeVideoApi.h"
#include "SrodPipeVideoDefine.pb.h"
#include "serial.h"
#include <thread>

using namespace std;

int InitCalibration(Srod::Device::CalibratingParam* p_cablib);
int DisplayCalibration(Srod::Device::CalibratingParam* p_cablib);

void CALLBACK TimerTest()
{
    printf("zzp ************** is timer timeout \n");
}

int CALLBACK PipeVideoCallback(void* pUser, int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength)
{
    switch (type)
    {
    case Srod::CallBackType::CB_CABLE_CAR_STATUS:
        cout << " callback is CB_CABLE_CAR_STATUS" << endl;
    case Srod::CallBackType::CB_CABLE_CAR_CTRL:
        cout << " callback is CB_CABLE_CAR_CTRL" << endl;
    case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
        cout << " callback is CB_CABLE_CAR_ATTRIBUTE" << endl;
    default:
        return -1;
    }
    return 0;
}

int CALLBACK DeviceCallbackInDeviceService(
    void* pUser,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    printf("zzp ************** callback type: %d err: %d len: %d\n", type, error, inLength);
    if (type == Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_ATTRIBUTE)
    {
        Srod::Device::CableCarAttributeParam cableCarParam;
        cableCarParam.ParseFromArray(pInParam, inLength);
        if (cableCarParam.type() == Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION)
            printf("cablecar soft version: %s \n", cableCarParam.attribute().soft_version().c_str());
        else if (cableCarParam.type() == Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_METER_CALIBRATING)
        {
            printf("CABLE_CAR_ATTR_METER_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = cableCarParam.mutable_attribute()->mutable_meter_calibrating();
            DisplayCalibration(cablib);
        }
    }
    else if (type == Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_STATUS)
    {
        Srod::Device::CableCarStatus cableStatus;
        cableStatus.ParseFromArray(pInParam, inLength);
        printf("CABLE_CAR_STATUS %d %d %d %d %d %d %d %d %d\n", cableStatus.power(),
               cableStatus.meter(),
               cableStatus.auto_lock_when_motor_stop(),
               cableStatus.cable_lock(),
               cableStatus.move(),
               cableStatus.auto_takeback(),
               cableStatus.wheel_diameter(),
               cableStatus.cable(),
               cableStatus.auto_takeback_gear());
    }
    else if (type == Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE)
    {
        Srod::Device::CarAttributeParam carParam;
        carParam.ParseFromArray(pInParam, inLength);
        if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_TOP)
            printf("car soft top version: %s \n", carParam.attribute().soft_version_top().c_str());
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LOW)
            printf("car soft low version: %s \n", carParam.attribute().soft_version_low().c_str());
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LIFT)
            printf("car soft lift version: %s \n", carParam.attribute().soft_version_lift().c_str());

        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PRESSURE_CALIBRATING)
        {
            printf("CAR_ATTR_PRESSURE_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_pressure_calibrating();
            DisplayCalibration(cablib);
        }
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_CABIN_PRESSURE_CALIBRATING)
        {
            printf("CAR_ATTR_CABIN_PRESSURE_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_cabin_pressure_calibrating();
            DisplayCalibration(cablib);
        }
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING)
        {
            printf("CAR_ATTR_LIFTER_PRESSURE_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_lifter_pressure_calibrating();
            DisplayCalibration(cablib);
        }
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PITCH_CALIBRATING)
        {
            printf("CAR_ATTR_PITCH_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_pitch_calibrating();
            DisplayCalibration(cablib);
        }
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_ROLL_CALIBRATING)
        {
            printf("CAR_ATTR_ROLL_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_roll_calibrating();
            DisplayCalibration(cablib);
        }
        else if (carParam.type() == Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING)
        {
            printf("CAR_ATTR_LIFTER_HEIGHT_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = carParam.mutable_attribute()->mutable_lifter_height_calibrating();
            DisplayCalibration(cablib);
        }
    }
    else if (type == Srod::CallBackType::SROD_CB_TYPE::CB_CAR_STATUS)
    {
        Srod::Device::CarStatus carStatus;
        carStatus.ParseFromArray(pInParam, inLength);
        printf("CAR_STATUS %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", carStatus.pressure(),
               carStatus.pitch(),
               carStatus.roll(),
               carStatus.move(),
               carStatus.move_speed(),
               carStatus.turn_speed(),
               carStatus.lifter_height(),
               carStatus.camera(),
               carStatus.auto_takeback(),
               carStatus.back_lamp(),
               carStatus.gps_lock(),
               carStatus.temperature(),
               carStatus.humidity(),
               carStatus.cable_lock(),
               carStatus.cable_lock_error(),
               carStatus.sub_lamp_pressure(),
               carStatus.lifter_pressure(),
               carStatus.cabin_pressure()
              );
    }
    else if (type == Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_ATTRIBUTE)
    {
        Srod::Device::PtzAttributeParam ptzParam;
        ptzParam.ParseFromArray(pInParam, inLength);
        if (ptzParam.type() == Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_SOFT_VERSION)
            printf("PTZ soft version: %s \n", ptzParam.attribute().soft_version().c_str());
        else if (ptzParam.type() == Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_PRESSURE_CALIBRATING)
        {
            printf("PTZ_ATTR_PRESSURE_CALIBRATING: ");
            Srod::Device::CalibratingParam* cablib = ptzParam.mutable_attribute()->mutable_pressure_calibrating();
            DisplayCalibration(cablib);
        }
    }
    else if (type == Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_STATUS)
    {
        Srod::Device::PtzStatus ptzStatus;
        ptzStatus.ParseFromArray(pInParam, inLength);
        printf("PTZ_STATUS %d %d %d %d %d %d %d %d %d %d %d %d %d\n", ptzStatus.h_angle(),
               ptzStatus.v_angle(),
               ptzStatus.pressure_lamp(),
               ptzStatus.pressure(),
               ptzStatus.zoom(),
               ptzStatus.focus(),
               ptzStatus.laser(),
               ptzStatus.demist(),
               ptzStatus.move(),
               ptzStatus.main_lamp(),
               ptzStatus.sub_lamp(),
               ptzStatus.v_speed(),
               ptzStatus.h_speed()
              );
    }
    return 0;
}

int CALLBACK JoystickCb(int p_type, void* p_buf, int* p_len, void* p_user)
{
    printf(" ****************** %d \n", *p_len);
    return 0;
}

serial::Serial* m_Serial = nullptr;
bool m_threadStart = true;
void ThreadFunc()
{
    while (m_threadStart)
    {
        char buf[128] = { 0 };
        int len = 128;
        int ret = m_Serial->read((uint8_t*)buf, len);
        printf(" **************** %d \n", ret);
    }
    return;
}

int main()
{
    /*float a = 10.22;
    int c = a;
    printf(" ******* %f %d\n", a, c);
    return 0;
    m_Serial = new serial::Serial("COM5", 115200);
    if (!m_Serial->isOpen())
    {
        m_Serial->close();
        delete m_Serial;
        return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    m_Serial->setTimeout(serial::Timeout::max(), 50, 0, 0, 0);
    std::thread* m_thread = new std::thread(ThreadFunc);

    getchar();
    m_threadStart = false;
    if (m_Serial != nullptr);
    m_Serial->close();
    delete m_Serial;*/
#if 1
    //PV库
    char buf[1024] = { 0 };
    int buflen = 1024;
    SROD_PV_Init();
    SROD_PV_StartService(PipeVideoCallback, nullptr);
    //SROD_PV_OpenDevice();
    /*int ret = SROD_PV_InitJoystick(1, JoystickCb, nullptr);
    printf(" ******************SROD_PV_InitJoystick %d \n", ret);
    ret = SROD_PV_StartJoystick("COM2", 115200);
    printf(" ******************SROD_PV_StartJoystick %d \n", ret);
    getchar();
    SROD_PV_StopJoystick();
    SROD_PV_UnInitJoystick();
    */
    /*
    SROD_PV_Login("ANONYMOUS_USER", (char*)"BFEBFBFF000906E9");
    Srod::PipeVideo::VideoOSDList m_OSDdata;
    char strCfg[51200] = { 0 };
    int len = 51200;
    int nRet = SROD_PV_VideoOSDOperation(1, nullptr, 0, strCfg, &len);
    std::cout << " *********ret " << nRet << std::endl;
    PBSerializer<Srod::PipeVideo::VideoOSDList>::ParseFromArray(m_OSDdata, strCfg, len);
    std::cout << " *********len " << len << " ***size " << m_OSDdata.osds_size() << std::endl;
    std::string str = m_OSDdata.DebugString();
    std::cout << str << std::endl;
    auto map1 = m_OSDdata.osds(0).osds();
    std::cout << " *********map size " << map1.size() << std::endl;
    */

    Srod::PipeVideo::Title taskInfo;
    taskInfo.set_username("wwe");
    taskInfo.set_videoname("wwe");
    taskInfo.set_task_name("wwe");
    taskInfo.set_task_number("wwe");
    taskInfo.set_inspect_location("wwe");
    taskInfo.set_inspect_org("wwe");
    taskInfo.set_inspector("wwe");
    taskInfo.set_inspect_date("wwe");
    taskInfo.set_inspect_direction("wwe");
    taskInfo.set_start_manhole_code("wwe");
    taskInfo.set_end_manhole_code("wwe");
    taskInfo.set_manhole_start_depth(12.1);
    taskInfo.set_pipe_type("wwe");
    taskInfo.set_pipe_matrial("wwe");
    taskInfo.set_pipe_diameter(12);
    taskInfo.set_pipe_length(11.2);
    taskInfo.set_longitude("wwe");
    taskInfo.set_latitude("wwe");
    taskInfo.set_altitude("wwe");
    taskInfo.set_remark("wwe");

    SROD_PV_InitDataService("./title.db");
    int len = taskInfo.ByteSizeLong();
    taskInfo.SerializeToArray(buf, 1024);
    int ret = SROD_PV_InsertTitle("./title.db", buf, len);
    printf(" ********* SROD_PV_InsertTitle %d\n", ret);
    SROD_PV_UninitDataService();
    /*
    int nRet;
    nRet = SROD_PV_InitDataService("./TEST.db");
    std::cout << " *********SROD_PV_InitDataService " << nRet << std::endl;
    Srod::PipeVideo::Bug bug;
    bug.set_username("admin");
    bug.set_video_id("video2");
    bug.set_image_id("image2");
    bug.set_type("type2");
    bug.set_name("bug2");
    bug.set_pipenumber("w1");
    bug.set_level(1);
    bug.set_length(10.5);
    bug.set_distance(110.1);
    bug.set_clock_description(1012);
    bug.set_remark("test db");
    bug.set_time_in_video(10);
    bug.set_updated_ts(1111);
    int len = bug.ByteSizeLong();
    bug.SerializeToArray(buf, buflen);
    nRet = SROD_PV_InsertBug(buf, len);
    std::cout << " *********SROD_PV_InsertBug " << nRet << std::endl;

    getchar();

    memset(buf, 0, buflen);
    Srod::PipeVideo::Bug Outbug;
    int Outlen = Outbug.ByteSizeLong();
    Outbug.SerializeToArray(buf, buflen);
    nRet = SROD_PV_QueryBug("image1", buf, &Outlen);
    Outbug.ParseFromArray(buf, Outlen);
    std::cout << " *********SROD_PV_QueryBug " << nRet << std::endl;
    std::cout << " *********SROD_PV_QueryBug " << Outbug.video_id().c_str() << "|" << Outbug.image_id().c_str() << "|" << Outbug.distance() << "|" << Outbug.clock_description()
              << "|" << Outbug.time_in_video() << "|" << Outbug.type().c_str() << "|" << Outbug.name().c_str() << "|" << Outbug.level() << "|"
              << Outbug.pipenumber() << "|" << Outbug.length() << "|" << Outbug.remark().c_str() << "|" << Outbug.updated_ts() << std::endl;

    getchar();

    bug.set_level(2);
    bug.set_length(20.5);
    bug.set_distance(80.1);
    len = bug.ByteSizeLong();
    memset(buf, 0, buflen);
    bug.SerializeToArray(buf, buflen);
    nRet = SROD_PV_UpdateBug(buf, len);
    std::cout << " *********SROD_PV_UpdateBug " << nRet << std::endl;
    */

    /*nRet = SROD_PV_DeleteBug("image2");
    std::cout << " *********SROD_PV_DeleteBug " << nRet << std::endl;
    getchar();*/
    /*
    std::cout << " *********SROD_PV_InitVideoProperty " << SROD_PV_InitVideoProperty() << endl;
    Srod::PipeVideo::VideoProperty videoAttr;
    int nRet = SROD_PV_GetVideoProperty(buf, &buflen);
    std::cout << " *********SROD_PV_GetVideoProperty " << nRet << endl;
    if (nRet == 0)
    {
        videoAttr.ParseFromArray(buf, buflen);
        printf(" **************** value %d %d %d %d %d \n", videoAttr.brightness(), videoAttr.contrast(), videoAttr.gray(),
               videoAttr.sharpness(), videoAttr.saturation());
    }
    SROD_PV_UninitVideoProperty();
    */

    /*
    Srod::PipeVideo::VideoOSD temp;
    temp.set_id("2");
    temp.set_username("ANONYMOUS_USER");
    temp.set_updated_ts(0x11);
    temp.set_head_font*/
    /*
    Srod::Device::CableCarCtrlParam value;
    value.set_type(Srod::Device::CABLE_CAR_CTRL_TAKEBACK);
    value.add_params(0);
    int len = value.ByteSizeLong();
    value.SerializeToArray(buf, 1024);
    printf(" len %d \n", len);
    int nRet = SROD_PV_CableCarCtrl(buf, len);

    memset(buf, 0, 1024);
    Srod::Device::PtzCtrlParam value2;
    value2.set_type(Srod::Device::PTZ_CTRL_DOWN);

    value2.add_params(0);
    len = value2.ByteSizeLong();
    value2.SerializeToArray(buf, 1024);
    nRet = SROD_PV_PtzCtrl(buf, len);
    */
    getchar();
    //SROD_PV_CloseDevice();
    SROD_PV_StopService();
    SROD_PV_UnInit();
#endif

#if 0 //数字
    std::cout << "Hello World!\n";
    char buf[1024] = { 0 };
    Srod::Device::DeviceInfo DeviceInfo;
    DeviceInfo.set_device_type("Digital");
    DeviceInfo.set_device_model("SD150");
    DeviceInfo.set_cable_car_ip("192.168.16.252");
    DeviceInfo.set_cable_car_port(8080);
    DeviceInfo.set_car_ip("192.168.16.253");
    DeviceInfo.set_car_port(8081);
    DeviceInfo.set_ptz_ip("192.168.16.253");
    DeviceInfo.set_ptz_port(8080);
    DeviceInfo.set_front_camera_ip("192.168.16.251");
    DeviceInfo.set_front_camera_port(8080);
    DeviceInfo.set_front_camera_username("admin");
    DeviceInfo.set_front_camera_password("admin123");
    DeviceInfo.set_back_camera_ip("192.168.16.250");
    DeviceInfo.set_back_camera_port(8080);
    DeviceInfo.set_back_camera_username("admin");
    DeviceInfo.set_back_camera_password("");
    DeviceInfo.set_cable_car_com("5");
    DeviceInfo.set_cable_car_baudrate(115200);
    DeviceInfo.set_car_com("0");
    DeviceInfo.set_car_baudrate(115200);
    DeviceInfo.set_joystick_com("COM5");
    DeviceInfo.set_joystick_baudrate(115200);
    int nSize = DeviceInfo.ByteSizeLong();
    DeviceInfo.SerializeToArray(buf, 1024);

    int nRet = SROD_Device_OpenDevice(buf, nSize, DeviceCallbackInDeviceService, nullptr);
    std::cout << " zzp *** SROD_Device_OpenDevice: " << nRet << endl;

    char buf1[1024] = { 0 };
    int nSize1 = 0;

    Srod::Device::CableCarAttributeParam cableCarParam;
    cableCarParam.set_op(Srod::Device::OP_GET);
    cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
    Srod::Device::CableCarAttribute* CableCarAttr = cableCarParam.mutable_attribute();
    CableCarAttr->set_manufacturer("");
    CableCarAttr->set_product_model("");
    CableCarAttr->set_product_id("");
    CableCarAttr->set_soft_version("");
    CableCarAttr->set_hard_version("");
    CableCarAttr->set_device_group_code("");
    CableCarAttr->set_time("");
    CableCarAttr->set_limit_current(0);
    Srod::Device::CalibratingParam* CalibParam = CableCarAttr->mutable_meter_calibrating();
    InitCalibration(CalibParam);
    nSize1 = cableCarParam.ByteSizeLong();
    cableCarParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CableCarAttribute(buf1, nSize1);
    std::cout << " zzp *** CABLE_CAR_ATTR_SOFT_VERSION: " << nRet << endl;

    cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_METER_CALIBRATING);
    nSize1 = cableCarParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    cableCarParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CableCarAttribute(buf1, nSize1);
    std::cout << " zzp *** CABLE_CAR_ATTR_METER_CALIBRATING: " << nRet << endl;

    Srod::Device::CableCarCtrlParam cableCarCtrlCmd;
    cableCarCtrlCmd.set_type(Srod::Device::CABLE_CAR_CTRL_TAKEBACK);
    cableCarCtrlCmd.add_params(1);
    nSize1 = cableCarCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    cableCarCtrlCmd.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CableCarCtrl(buf1, nSize1);
    std::cout << " zzp *** CABLE_CAR_CTRL_TAKEBACK: " << nRet << endl;

    Srod::Device::CarAttributeParam carParam;
    carParam.set_op(Srod::Device::OP_GET);
    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_TOP);
    Srod::Device::CarAttribute* pCarAttr = carParam.mutable_attribute();
    pCarAttr->set_manufacturer("");
    pCarAttr->set_product_model("");
    pCarAttr->set_product_id("");
    pCarAttr->set_soft_version_top("");
    pCarAttr->set_soft_version_low("");
    pCarAttr->set_soft_version_lift("");
    pCarAttr->set_car_mileage(0);
    pCarAttr->set_hard_version("");
    pCarAttr->set_device_group_code("");
    pCarAttr->set_time("");
    pCarAttr->set_wheel_diameter("");
    Srod::Device::CalibratingParam* speedCalib = pCarAttr->mutable_pressure_calibrating();
    InitCalibration(speedCalib);
    speedCalib = pCarAttr->mutable_pitch_calibrating();
    InitCalibration(speedCalib);
    speedCalib = pCarAttr->mutable_roll_calibrating();
    InitCalibration(speedCalib);
    speedCalib = pCarAttr->mutable_lifter_height_calibrating();
    InitCalibration(speedCalib);
    speedCalib = pCarAttr->mutable_lifter_pressure_calibrating();
    InitCalibration(speedCalib);
    speedCalib = pCarAttr->mutable_cabin_pressure_calibrating();
    InitCalibration(speedCalib);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_SOFT_VERSION_TOP: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LOW);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_SOFT_VERSION_LOW: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LIFT);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_SOFT_VERSION_LIFT: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PRESSURE_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_PRESSURE_CALIBRATING: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_CABIN_PRESSURE_CALIBRATING: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_LIFTER_PRESSURE_CALIBRATING: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PITCH_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_PITCH_CALIBRATING: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_ROLL_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_ROLL_CALIBRATING: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarAttribute(buf1, nSize1);
    std::cout << " zzp *** CAR_ATTR_LIFTER_HEIGHT_CALIBRATING: " << nRet << endl;

    Srod::Device::CarCtrlParam carCtrlCmd;
    carCtrlCmd.set_type(Srod::Device::CAR_CTRL_BACK_LAMP);
    carCtrlCmd.add_params(0);
    nSize1 = carCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    carCtrlCmd.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarCtrl(buf1, nSize1);
    std::cout << " zzp *** CAR_CTRL_BACK_LAMP: " << nRet << endl;

    carCtrlCmd.mutable_params()->Clear();
    carCtrlCmd.set_type(Srod::Device::CAR_CTRL_MOVE_FORWARD);
    carCtrlCmd.add_params(0x01);
    carCtrlCmd.add_params(0x05);
    nSize1 = carCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    carCtrlCmd.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_CarCtrl(buf1, nSize1);
    std::cout << " zzp *** CAR_CTRL_MOVE_FORWARD: " << nRet << endl;


    Srod::Device::PtzAttributeParam ptzParam;
    ptzParam.set_op(Srod::Device::OPERATION_TYPE::OP_GET);
    ptzParam.set_type(Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_SOFT_VERSION);
    Srod::Device::PtzAttribute* ptzAttr = ptzParam.mutable_attribute();
    ptzAttr->set_manufacturer("");
    ptzAttr->set_product_model("");
    ptzAttr->set_product_id("");
    ptzAttr->set_soft_version("");
    ptzAttr->set_hard_version("");
    ptzAttr->set_device_group_code("");
    ptzAttr->set_time("");
    Srod::Device::CalibratingParam* ptzCalib = ptzAttr->mutable_pressure_calibrating();
    InitCalibration(ptzCalib);
    nSize1 = ptzParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    ptzParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_PtzAttribute(buf1, nSize1);
    std::cout << " zzp *** PTZ_ATTR_SOFT_VERSION: " << nRet << endl;

    ptzParam.set_type(Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_PRESSURE_CALIBRATING);
    nSize1 = ptzParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    ptzParam.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_PtzAttribute(buf1, nSize1);
    std::cout << " zzp *** PTZ_ATTR_PRESSURE_CALIBRATING: " << nRet << endl;

    Srod::Device::PtzCtrlParam ptzCtrlCmd;
    ptzCtrlCmd.set_type(Srod::Device::PTZ_CTRL_MAIN_LAMP);
    ptzCtrlCmd.add_params(0);
    nSize1 = ptzCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    ptzCtrlCmd.SerializeToArray(buf1, 1024);
    nRet = SROD_Device_PtzCtrl(buf1, nSize1);
    std::cout << " zzp *** PTZ_CTRL_MAIN_LAMP: " << nRet << endl;

    getchar();
    nRet = SROD_Device_CloseDevice();
    std::cout << " zzp *** SROD_Device_CloseDevice: " << nRet << endl;

    return 0;

    //模拟
    //#else
    std::cout << "Hello World!\n";
    char buf[1024] = { 0 };
    Srod::Device::DeviceInfo DeviceInfo;
    DeviceInfo.set_device_type("Analog");
    DeviceInfo.set_device_model("SD9200C");
    DeviceInfo.set_cable_car_ip("192.168.16.252");
    DeviceInfo.set_cable_car_port(8080);
    DeviceInfo.set_car_ip("192.168.16.253");
    DeviceInfo.set_car_port(8081);
    DeviceInfo.set_ptz_ip("192.168.16.253");
    DeviceInfo.set_ptz_port(8080);
    DeviceInfo.set_front_camera_ip("192.168.16.251");
    DeviceInfo.set_front_camera_port(8080);
    DeviceInfo.set_front_camera_username("admin");
    DeviceInfo.set_front_camera_password("admin123");
    DeviceInfo.set_back_camera_ip("192.168.16.250");
    DeviceInfo.set_back_camera_port(8080);
    DeviceInfo.set_back_camera_username("admin");
    DeviceInfo.set_back_camera_password("");
    DeviceInfo.set_cable_car_com("COM4");
    DeviceInfo.set_cable_car_baudrate(115200);
    DeviceInfo.set_car_com("COM3");
    DeviceInfo.set_car_baudrate(9600);
    DeviceInfo.set_joystick_com("COM8");
    DeviceInfo.set_joystick_baudrate(9600);
    int nSize = DeviceInfo.ByteSizeLong();
    DeviceInfo.SerializeToArray(buf, 1024);

    int nRet = SROD_Device_OpenDevice(buf, nSize, DeviceCallbackInDeviceService, nullptr);
    std::cout << " zzp *** SROD_Device_OpenDevice: " << nRet << endl;
    if (nRet != 0)
        return 0;

    char buf1[1024] = { 0 };
    int nSize1 = 0;

    Srod::Device::CableCarAttributeParam cableCarParam;
    cableCarParam.set_op(Srod::Device::OP_GET);
    cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
    Srod::Device::CableCarAttribute* CableCarAttr = cableCarParam.mutable_attribute();
    CableCarAttr->set_manufacturer("");
    CableCarAttr->set_product_model("");
    CableCarAttr->set_product_id("");
    CableCarAttr->set_soft_version("");
    CableCarAttr->set_hard_version("");
    CableCarAttr->set_device_group_code("");
    CableCarAttr->set_time("");
    CableCarAttr->set_limit_current(0);
    Srod::Device::CalibratingParam* CalibParam = CableCarAttr->mutable_meter_calibrating();
    InitCalibration(CalibParam);
    nSize1 = cableCarParam.ByteSizeLong();
    cableCarParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CableCarAttribute(buf1, nSize1);
    //std::cout << " zzp *** CABLE_CAR_ATTR_SOFT_VERSION: " << nRet << endl;

    cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_METER_CALIBRATING);
    nSize1 = cableCarParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    cableCarParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CableCarAttribute(buf1, nSize1);
    //std::cout << " zzp *** CABLE_CAR_ATTR_METER_CALIBRATING: " << nRet << endl;

    Srod::Device::CableCarCtrlParam cableCarCtrlCmd;
    cableCarCtrlCmd.set_type(Srod::Device::CABLE_CAR_CTRL_TAKEBACK);
    cableCarCtrlCmd.add_params(1);
    nSize1 = cableCarCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    cableCarCtrlCmd.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CableCarCtrl(buf1, nSize1);
    //std::cout << " zzp *** CABLE_CAR_CTRL_TAKEBACK: " << nRet << endl;


    Srod::Device::CarAttributeParam carParam;
    carParam.set_op(Srod::Device::OP_GET);
    carParam.set_type(Srod::Device::CAR_ATTR_SOFT_VERSION_LOW);
    Srod::Device::CarAttribute* CarAttr = carParam.mutable_attribute();
    CarAttr->set_manufacturer("");
    CarAttr->set_product_model("");
    CarAttr->set_product_id("");
    CarAttr->set_soft_version_low("");
    CarAttr->set_soft_version_top("");
    CarAttr->set_soft_version_lift("");
    CarAttr->set_soft_version_sub("");
    CarAttr->set_hard_version("");
    CarAttr->set_device_group_code("");
    CarAttr->set_time("");
    CarAttr->set_wheel_diameter("");
    CarAttr->set_car_mileage(0);
    InitCalibration(CarAttr->mutable_speed_calibrating());
    InitCalibration(CarAttr->mutable_pressure_calibrating());
    InitCalibration(CarAttr->mutable_pitch_calibrating());
    InitCalibration(CarAttr->mutable_roll_calibrating());
    InitCalibration(CarAttr->mutable_lifter_height_calibrating());
    InitCalibration(CarAttr->mutable_lifter_pressure_calibrating());
    InitCalibration(CarAttr->mutable_sub_lamp_pressure_calibrating());
    CalibParam = CarAttr->mutable_cabin_pressure_calibrating();
    InitCalibration(CalibParam);
    nSize1 = carParam.ByteSizeLong();
    carParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CarAttribute(buf1, nSize1);
    //std::cout << " zzp *** CAR_ATTR_SOFT_VERSION_LOW: " << nRet << endl;

    carParam.set_type(Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
    nSize1 = carParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    carParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CarAttribute(buf1, nSize1);
    //std::cout << " zzp *** CAR_ATTR_CABIN_PRESSURE_CALIBRATING: " << nRet << endl;

    Srod::Device::CarCtrlParam carCtrlCmd;
    carCtrlCmd.set_type(Srod::Device::CAR_CTRL_ILFTER_UP);
    carCtrlCmd.add_params(1);
    nSize1 = carCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    carCtrlCmd.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_CarCtrl(buf1, nSize1);
    //std::cout << " zzp *** CAR_CTRL_ILFTER_UP: " << nRet << endl;

    Srod::Device::PtzAttributeParam ptzParam;
    ptzParam.set_op(Srod::Device::OP_GET);
    ptzParam.set_type(Srod::Device::PTZ_ATTR_SOFT_VERSION);
    Srod::Device::PtzAttribute* PtzAttr = ptzParam.mutable_attribute();
    PtzAttr->set_manufacturer("");
    PtzAttr->set_product_model("");
    PtzAttr->set_product_id("");
    PtzAttr->set_soft_version("");
    PtzAttr->set_hard_version("");
    PtzAttr->set_device_group_code("");
    PtzAttr->set_time("123");
    CalibParam = PtzAttr->mutable_pressure_calibrating();
    InitCalibration(CalibParam);
    nSize1 = ptzParam.ByteSizeLong();
    ptzParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_PtzAttribute(buf1, nSize1);
    //std::cout << " zzp *** PTZ_ATTR_SOFT_VERSION: " << nRet << endl;

    ptzParam.set_type(Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING);
    nSize1 = ptzParam.ByteSizeLong();
    memset(buf1, 0, 1024);
    ptzParam.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_PtzAttribute(buf1, nSize1);
    //std::cout << " zzp *** PTZ_ATTR_PRESSURE_CALIBRATING: " << nRet << endl;

    Srod::Device::PtzCtrlParam ptzCtrlCmd;
    ptzCtrlCmd.set_type(Srod::Device::PTZ_CTRL_UP);
    ptzCtrlCmd.add_params(1);
    nSize1 = ptzCtrlCmd.ByteSizeLong();
    memset(buf1, 0, 1024);
    ptzCtrlCmd.SerializeToArray(buf1, 1024);
    //nRet = SROD_Device_PtzCtrl(buf1, nSize1);
    //std::cout << " zzp *** PTZ_CTRL_UP: " << nRet << endl;

    getchar();
    nRet = SROD_Device_CloseDevice();
    std::cout << " zzp *** SROD_Device_CloseDevice: " << nRet << endl;
#endif
    return 0;
}

int InitCalibration(Srod::Device::CalibratingParam* p_cablib)
{
    p_cablib->set_calibrating_low(0);
    p_cablib->set_calibrating_high(0);
    p_cablib->set_measure_low(0);
    p_cablib->set_measure_high(0);
    p_cablib->set_limit_low(0);
    p_cablib->set_limit_high(0);
    p_cablib->set_alarm_low(0);
    p_cablib->set_alarm_high(0);
    return 0;
}

int DisplayCalibration(Srod::Device::CalibratingParam* p_cablib)
{
    printf("CALIBRATING: %d %d %d %d %d %d %d %d\n", p_cablib->calibrating_low(),
           p_cablib->calibrating_high(),
           p_cablib->measure_low(),
           p_cablib->measure_high(),
           p_cablib->alarm_low(),
           p_cablib->alarm_high(),
           p_cablib->limit_low(),
           p_cablib->limit_high());
    return 0;
}