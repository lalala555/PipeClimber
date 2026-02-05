#include "DeviceService.h"
#include "../../../include/SrodDeviceApi.h"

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
    DeviceService* pSrv = (DeviceService*)pUser;
    pSrv->OnCB(type, error, pInParam, inLength);
    return 0;
}


DeviceService::DeviceService()
{
    m_pCallback = nullptr;
    m_pUser = nullptr;
    m_camera = 0;
    m_bCableCarAttrReady = false;
    m_bCarAttrReady = false;
}

int DeviceService::OpenDevice(Srod::Device::DeviceInfo& device, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type)
{
    m_pCallback = p_lpCallback;
    m_pUser = p_pUser;
    m_device = device;
    char buf[2048] = { 0 };
    int size = device.ByteSizeLong();
    device.SerializeToArray(buf, 2048);
    int ret = SROD_Device_OpenDevice(buf, size, DeviceCallbackInDeviceService, this, p_type);
    return ret;
}

int DeviceService::CloseDevice()
{
    int ret = SROD_Device_CloseDevice();
    m_bCableCarAttrReady = false;
    m_bCarAttrReady = false;
    m_device.Clear();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::OnCB(int type, int error, void* pInParam, int inLength)
{
    char buf[1024] = { 0 };
    int bufLength = 1024;
    void* pNewParam = pInParam;
    int newLength = inLength;
    int size = 0;
    switch (type)
    {
    case Srod::CallBackType::CB_CABLE_CAR_CTRL:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
        }
        break;
    case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            Srod::Device::CableCarAttributeParam temp;
            temp.ParseFromArray(pInParam, inLength);
            m_cableCarAttr = temp.attribute();
            m_bCableCarAttrReady = true;
        }
        break;
    case Srod::CallBackType::CB_CABLE_CAR_STATUS:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_cableCarStatus.ParseFromArray(pInParam, inLength);
            //CalculateCableCarStatus();
            size = m_cableCarStatus.ByteSizeLong();
            m_cableCarStatus.SerializeToArray(buf, bufLength);
            pNewParam = buf;
            newLength = size;
        }
        break;
    case Srod::CallBackType::CB_CAR_CTRL:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
        }
        break;
    case Srod::CallBackType::CB_CAR_ATTRIBUTE:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_carAttr.ParseFromArray(pInParam, inLength);
            m_bCarAttrReady = true;
        }
        break;
    case Srod::CallBackType::CB_CAR_STATUS:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_carStatus.ParseFromArray(pInParam, inLength);
            //CalculateCarStatus();
            size = m_carStatus.ByteSizeLong();
            m_carStatus.SerializeToArray(buf, bufLength);
            pNewParam = buf;
            newLength = size;
        }
        break;
    case Srod::CallBackType::CB_PTZ_CTRL:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
        }
        break;
    case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_ptzAttr.ParseFromArray(pInParam, inLength);
        }
        break;
    case Srod::CallBackType::CB_PTZ_STATUS:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_ptzStatus.ParseFromArray(pInParam, inLength);
            //CalculatePtzStatus();
            size = m_ptzStatus.ByteSizeLong();
            m_ptzStatus.SerializeToArray(buf, bufLength);
            pNewParam = buf;
            newLength = size;
        }
        break;
    default:
        break;
    }

    if (m_pCallback)
        m_pCallback(m_pUser, type, error, pNewParam, newLength, nullptr, nullptr);

    return 0;
}

int DeviceService::SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    return SROD_Device_DeviceConnectCB(p_type, p_lpCallback, p_pUser);
}

void DeviceService::GetDeviceInfo(Srod::Device::DeviceInfo& device)
{
    device = m_device;
}

int DeviceService::CableCarCtrl(Srod::Device::CableCarCtrlParam param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    ret = SROD_Device_CableCarCtrl(buf, size);

    return ret;
}

int DeviceService::GetCableCarAttribute(Srod::Device::CableCarAttribute& cableCarAttr)
{
    if (!m_bCableCarAttrReady)
        return Srod::Error::SROD_ERR_NOT_READY;

    unique_lock<std::recursive_mutex> lock(m_mutex);
    cableCarAttr = m_cableCarAttr;
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::SetCableCarAttribute(Srod::Device::CableCarAttributeParam& param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    ret = SROD_Device_CableCarAttribute(buf, size);
    return ret;
}

int DeviceService::GetCableCarStatus(Srod::Device::CableCarStatus& cableCarStatus)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    cableCarStatus = m_cableCarStatus;

    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::CarCtrl(Srod::Device::CarCtrlParam param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    if (param.type() == Srod::Device::CAR_CTRL::CAR_CTRL_CAMERA_SWITCH)
    {
        m_camera = param.params().at(0);
        if (m_device.device_type() == "Analog")
            ret = SROD_Device_CarCtrl(buf, size);
    }
    else
        ret = SROD_Device_CarCtrl(buf, size);
    return ret;
}

int DeviceService::GetCarAttribute(Srod::Device::CarAttribute& carAttr)
{
    if (!m_bCarAttrReady)
        return Srod::Error::SROD_ERR_NOT_READY;

    unique_lock<std::recursive_mutex> lock(m_mutex);
    carAttr = m_carAttr;

    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::SetCarAttribute(Srod::Device::CarAttributeParam& param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    ret = SROD_Device_CarAttribute(buf, size);
    return ret;
}

int DeviceService::GetCarStatus(Srod::Device::CarStatus& carStatus)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    carStatus = m_carStatus;

    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::GetCurrentCamera()
{
    return m_camera;
}

int DeviceService::PtzCtrl(Srod::Device::PtzCtrlParam param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    ret = SROD_Device_PtzCtrl(buf, size);
    return ret;
}

int DeviceService::GetPtzAttribute(Srod::Device::PtzAttribute& ptzAttr)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    ptzAttr = m_ptzAttr;

    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::SetPtzAttribute(Srod::Device::PtzAttributeParam& param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024] = { 0 };
    int size = param.ByteSizeLong();
    param.SerializeToArray(buf, 1024);
    ret = SROD_Device_PtzAttribute(buf, size);
    return ret;
}

int DeviceService::GetPtzStatus(Srod::Device::PtzStatus& ptzStatus)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    ptzStatus = m_ptzStatus;

    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceService::ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen)
{
    return SROD_Device_ChangeSerial(p_type, p_cablecar, p_cablelen, p_car, p_carlen);
}

int DeviceService::JoystickInit(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return SROD_Device_InitJoystick(p_type, p_func, p_user, p_serial, p_baud);
}

void DeviceService::JoystickUninit()
{
    SROD_Device_UnInitJoystick();
}

int DeviceService::JoystickStart()
{
    return SROD_Device_StartJoystick();
}

void DeviceService::JoystickStop()
{
    SROD_Device_StopJoystick();
}

int DeviceService::SetSerialPort(int p_type, const char* p_serial, int p_baud)
{
    return SROD_Device_SetJoystick(p_type, p_serial, p_baud);
}

void DeviceService::JoystickStatus(void* p_pInParam, int p_inLength)
{
    SROD_Device_JoystickStatus(p_pInParam, p_inLength);
}

void DeviceService::JoystickChannel(int p_channel)
{
    SROD_Device_JoystickChannel(p_channel);
}

int DeviceService::GetJoystickChannel()
{
    return SROD_Device_GetJoystickChannel();
}

void DeviceService::CalculateParamAB(float& a, float& b, int calibratingLow, int calibratingHigh, int measureLow, int measureHigh)
{
    a = 1.0;
    b = 0.0;
    if ((measureHigh - measureLow) != 0)
    {
        a = (float)(calibratingHigh - calibratingLow) / (float)(measureHigh - measureLow);
        b = (float)calibratingLow - (float)measureLow * a;
    }
}

void DeviceService::CalculateCableCarStatus()
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    float a = 1.0;
    float b = 0.0;
    int newValue = 0;

    CalculateParamAB(a, b,
                     m_cableCarAttr.meter_calibrating().calibrating_low(),
                     m_cableCarAttr.meter_calibrating().calibrating_high(),
                     m_cableCarAttr.meter_calibrating().measure_low(),
                     m_cableCarAttr.meter_calibrating().measure_high());
    newValue = (int)(a * m_cableCarStatus.meter() + b);
    newValue = max(newValue, m_cableCarAttr.meter_calibrating().limit_low());
    newValue = min(newValue, m_cableCarAttr.meter_calibrating().limit_high());
    m_cableCarStatus.set_meter(newValue);
}

void DeviceService::CalculateCarStatus()
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    float a = 1.0;
    float b = 0.0;
    int newValue = 0;

    CalculateParamAB(a, b,
                     m_carAttr.pressure_calibrating().calibrating_low(),
                     m_carAttr.pressure_calibrating().calibrating_high(),
                     m_carAttr.pressure_calibrating().measure_low(),
                     m_carAttr.pressure_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.pressure() + b);
    newValue = max(newValue, m_carAttr.pressure_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.pressure_calibrating().limit_high());
    m_carStatus.set_pressure(newValue);

    CalculateParamAB(a, b,
                     m_carAttr.pitch_calibrating().calibrating_low(),
                     m_carAttr.pitch_calibrating().calibrating_high(),
                     m_carAttr.pitch_calibrating().measure_low(),
                     m_carAttr.pitch_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.pitch() + b);
    newValue = max(newValue, m_carAttr.pitch_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.pitch_calibrating().limit_high());
    m_carStatus.set_pitch(newValue);

    CalculateParamAB(a, b,
                     m_carAttr.roll_calibrating().calibrating_low(),
                     m_carAttr.roll_calibrating().calibrating_high(),
                     m_carAttr.roll_calibrating().measure_low(),
                     m_carAttr.roll_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.roll() + b);
    newValue = max(newValue, m_carAttr.roll_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.roll_calibrating().limit_high());
    m_carStatus.set_roll(newValue);

    CalculateParamAB(a, b,
                     m_carAttr.lifter_height_calibrating().calibrating_low(),
                     m_carAttr.lifter_height_calibrating().calibrating_high(),
                     m_carAttr.lifter_height_calibrating().measure_low(),
                     m_carAttr.lifter_height_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.lifter_height() + b);
    newValue = max(newValue, m_carAttr.lifter_height_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.lifter_height_calibrating().limit_high());
    m_carStatus.set_lifter_height(newValue);

    CalculateParamAB(a, b,
                     m_carAttr.lifter_pressure_calibrating().calibrating_low(),
                     m_carAttr.lifter_pressure_calibrating().calibrating_high(),
                     m_carAttr.lifter_pressure_calibrating().measure_low(),
                     m_carAttr.lifter_pressure_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.lifter_pressure() + b);
    newValue = max(newValue, m_carAttr.lifter_pressure_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.lifter_pressure_calibrating().limit_high());
    m_carStatus.set_lifter_pressure(newValue);

    CalculateParamAB(a, b,
                     m_carAttr.cabin_pressure_calibrating().calibrating_low(),
                     m_carAttr.cabin_pressure_calibrating().calibrating_high(),
                     m_carAttr.cabin_pressure_calibrating().measure_low(),
                     m_carAttr.cabin_pressure_calibrating().measure_high());
    newValue = (int)(a * m_carStatus.cabin_pressure() + b);
    newValue = max(newValue, m_carAttr.cabin_pressure_calibrating().limit_low());
    newValue = min(newValue, m_carAttr.cabin_pressure_calibrating().limit_high());
    m_carStatus.set_cabin_pressure(newValue);
}

void DeviceService::CalculatePtzStatus()
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    float a = 1.0;
    float b = 0.0;
    int newValue = 0;

    CalculateParamAB(a, b,
                     m_ptzAttr.pressure_calibrating().calibrating_low(),
                     m_ptzAttr.pressure_calibrating().calibrating_high(),
                     m_ptzAttr.pressure_calibrating().measure_low(),
                     m_ptzAttr.pressure_calibrating().measure_high());
    newValue = (int)(a * m_ptzStatus.pressure() + b);
    newValue = max(newValue, m_ptzAttr.pressure_calibrating().limit_low());
    newValue = min(newValue, m_ptzAttr.pressure_calibrating().limit_high());
    m_ptzStatus.set_pressure(newValue);
}

void DeviceService::GetDeviceAttribute(int p_type)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    int length = 1024;
    char buf[1024] = { 0 };
    int size = 0;

    if (p_type == 0 || p_type == 1)
    {
        Srod::Device::CableCarAttributeParam cableCarParam;
        cableCarParam.set_op(Srod::Device::OP_GET);
        //cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
        Srod::Device::CableCarAttribute* CableCarAttr = cableCarParam.mutable_attribute();
        CableCarAttr->set_manufacturer("");
        CableCarAttr->set_product_model("");
        CableCarAttr->set_product_id("");
        CableCarAttr->set_soft_version("");
        CableCarAttr->set_hard_version("");
        CableCarAttr->set_device_group_code("");
        CableCarAttr->set_time("");
        CableCarAttr->set_limit_current(0);
        InitCalibration(CableCarAttr->mutable_meter_calibrating());
        cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_METER_CALIBRATING);
        size = cableCarParam.ByteSizeLong();
        cableCarParam.SerializeToArray(buf, length);
        ret = SROD_Device_CableCarAttribute(buf, size);
    }
    if (p_type == 0 || p_type == 2)
    {
        Srod::Device::CarAttributeParam carParam;
        carParam.set_op(Srod::Device::OP_GET);
        Srod::Device::CarAttribute* CarAttr = carParam.mutable_attribute();
        CarAttr->set_manufacturer("");
        CarAttr->set_product_id("");
        CarAttr->set_product_model("");
        CarAttr->set_soft_version_top("");
        CarAttr->set_soft_version_low("");
        CarAttr->set_soft_version_lift("");
        CarAttr->set_car_mileage(0);
        CarAttr->set_hard_version("");
        CarAttr->set_device_group_code("");
        CarAttr->set_time("");
        CarAttr->set_wheel_diameter("");
        carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PRESSURE_CALIBRATING);
        InitCalibration(carParam.mutable_attribute()->mutable_pressure_calibrating());
        InitCalibration(carParam.mutable_attribute()->mutable_cabin_pressure_calibrating());
        InitCalibration(carParam.mutable_attribute()->mutable_lifter_pressure_calibrating());
        InitCalibration(carParam.mutable_attribute()->mutable_pitch_calibrating());
        InitCalibration(carParam.mutable_attribute()->mutable_roll_calibrating());
        InitCalibration(carParam.mutable_attribute()->mutable_lifter_height_calibrating());
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);

        /*carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);

        carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING);
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);*/

        carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PITCH_CALIBRATING);
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);

        carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_ROLL_CALIBRATING);
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);

        carParam.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING);
        size = carParam.ByteSizeLong();
        memset(buf, 0, length);
        carParam.SerializeToArray(buf, length);
        ret = SROD_Device_CarAttribute(buf, size);
    }
    if (p_type == 0 || p_type == 3)
    {
        Srod::Device::PtzAttributeParam ptzParam;
        ptzParam.set_op(Srod::Device::OP_GET);
        ptzParam.set_type(Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_PRESSURE_CALIBRATING);
        Srod::Device::PtzAttribute* PtzAttr = ptzParam.mutable_attribute();
        PtzAttr->set_manufacturer("");
        PtzAttr->set_product_model("");
        PtzAttr->set_product_id("");
        PtzAttr->set_soft_version("");
        PtzAttr->set_hard_version("");
        PtzAttr->set_device_group_code("");
        PtzAttr->set_time("");
        InitCalibration(ptzParam.mutable_attribute()->mutable_pressure_calibrating());
        size = ptzParam.ByteSizeLong();
        memset(buf, 0, length);
        ptzParam.SerializeToArray(buf, length);
        ret = SROD_Device_PtzAttribute(buf, size);
    }
    if (p_type == 4)
    {
        Srod::Device::CableCarAttributeParam cableCarParam;
        cableCarParam.set_op(Srod::Device::OP_GET);
        //cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
        Srod::Device::CableCarAttribute* CableCarAttr = cableCarParam.mutable_attribute();
        CableCarAttr->set_manufacturer("");
        CableCarAttr->set_product_model("");
        CableCarAttr->set_product_id("");
        CableCarAttr->set_soft_version("");
        CableCarAttr->set_hard_version("");
        CableCarAttr->set_device_group_code("");
        CableCarAttr->set_time("");
        CableCarAttr->set_limit_current(0);
        InitCalibration(CableCarAttr->mutable_meter_calibrating());
        InitEleData(CableCarAttr->mutable_ele_data());
        cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_ELE);
        size = cableCarParam.ByteSizeLong();
        cableCarParam.SerializeToArray(buf, length);
        ret = SROD_Device_CableCarAttribute(buf, size);
    }
    if (p_type == 5)
    {
        Srod::Device::CableCarAttributeParam cableCarParam;
        cableCarParam.set_op(Srod::Device::OP_GET);
        //cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
        Srod::Device::CableCarAttribute* CableCarAttr = cableCarParam.mutable_attribute();
        CableCarAttr->set_manufacturer("");
        CableCarAttr->set_product_model("");
        CableCarAttr->set_product_id("");
        CableCarAttr->set_soft_version("");
        CableCarAttr->set_hard_version("");
        CableCarAttr->set_device_group_code("");
        CableCarAttr->set_time("");
        CableCarAttr->set_limit_current(0);
        InitCalibration(CableCarAttr->mutable_meter_calibrating());
        InitPullData(CableCarAttr->mutable_pull_data());
        cableCarParam.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_PULL);
        size = cableCarParam.ByteSizeLong();
        cableCarParam.SerializeToArray(buf, length);
        ret = SROD_Device_CableCarAttribute(buf, size);
    }
}

void DeviceService::InitCalibration(Srod::Device::CalibratingParam* p_calib)
{
    p_calib->set_calibrating_low(0);
    p_calib->set_calibrating_high(0);
    p_calib->set_measure_low(0);
    p_calib->set_measure_high(0);
    p_calib->set_limit_low(0);
    p_calib->set_limit_high(0);
    p_calib->set_alarm_low(0);
    p_calib->set_alarm_high(0);
}

void DeviceService::InitEleData(Srod::Device::EleParam* p_calib)
{
    p_calib->set_isopen(0);
    p_calib->set_pvalue(0);
}

void DeviceService::InitPullData(Srod::Device::PullParam* p_calib)
{
    p_calib->set_onepull(0);
    p_calib->set_twopull(0);
    p_calib->set_threepull(0);
    p_calib->set_fourpull(0);
    p_calib->set_fivepull(0);
    p_calib->set_sixpull(0);
    p_calib->set_sevenpull(0);
    p_calib->set_eightpull(0);
    p_calib->set_ninepull(0);
}

int DeviceService::UsbCameraCtrl(int p_type, std::string cmd, int p_len)
{
    return SROD_Device_UsbPtzCtrl(p_type, cmd, p_len);
}
