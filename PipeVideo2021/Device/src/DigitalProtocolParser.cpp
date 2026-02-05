#include "DigitalProtocolParser.h"
#include "DigitalProtocol.h"
#include "logger.h"

using namespace DigitalProtocolDef;

DigitalProtocolParser::DigitalProtocolParser()
{
}

int DigitalProtocolParser::Serialize(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_Len, int& p_LenOut, int& p_TimeoutOut)
{
    p_LenOut = 128;
    p_TimeoutOut = 300;
    if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_CABLECAR)
        p_Len = SerializeCableCar(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    else if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_CAR)
        p_Len = SerializeCar(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    else if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_PTZ)
        p_Len = SerializePtz(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    /*else if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_JOYSTICK)
        p_Len = SerializeJoystick(p_ProtocolCmd, p_Cmd);*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DigitalProtocolParser::Parse(CmdStruct& p_ProtocolCmd, uint8_t* p_Cmd, int p_Len)
{
    int nLen = DigitalProtocol::EscapeRecvCmd(p_Cmd + 2, p_Len - 3);
    uint8_t pactType = p_Cmd[2];
    uint8_t SlaveCode = p_Cmd[3];
    uint8_t cmdCode = p_Cmd[4];
    uint8_t totalLen = p_Cmd[5];
    uint8_t cmdH = p_Cmd[7];
    uint8_t cmdL = p_Cmd[8];
    Srod::Device::CalibratingParam* tempCalib = nullptr;
    Srod::Device::EleParam* eleCalib = nullptr;
    Srod::Device::PullParam* pullCalib = nullptr;
    int deviceType = 0;

    if (SlaveCode == (uint8_t)0x01)
    {
        deviceType = (int)CmdDevice::DEVICE_CMD_CABLECAR;
        p_ProtocolCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.cableCarAttr.set_op(Srod::Device::OPERATION_TYPE::OP_GET);
        if (cmdH == (uint8_t)0x2A && cmdL == (uint8_t)0x04)
        {
            p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_SOFT_VERSION);
            Srod::Device::CableCarAttribute* carblecarAttr = p_ProtocolCmd.cableCarAttr.mutable_attribute();
            carblecarAttr->set_soft_version((char*)(p_Cmd + 9), totalLen - 2);
        }
        else if (cmdH == (uint8_t)0x2A && cmdL == (uint8_t)0x13)
        {
            p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_METER_CALIBRATING);
            tempCalib = p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_meter_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x2C && cmdL == (uint8_t)0x09)
        {
            p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_ELE);
            eleCalib = p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_ele_data();

            int val = (int)p_Cmd[9];
            eleCalib->set_isopen(val);
            val = (int)p_Cmd[10];
            eleCalib->set_pvalue(val);
        }
        else if (cmdH == (uint8_t)0x2C && cmdL == (uint8_t)0x0A)
        {
            p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTRIBUTE::CABLE_CAR_ATTR_PULL);
            pullCalib = p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_pull_data();

            int val = (int)((p_Cmd[9] << 8) + p_Cmd[10]);
            pullCalib->set_onepull(val);
            val = (int)((p_Cmd[11] << 8) + p_Cmd[12]);
            pullCalib->set_twopull(val);
            val = (int)((p_Cmd[13] << 8) + p_Cmd[14]);
            pullCalib->set_threepull(val);
            val = (int)((p_Cmd[15] << 8) + p_Cmd[16]);
            pullCalib->set_fourpull(val);
            val = (int)((p_Cmd[17] << 8) + p_Cmd[18]);
            pullCalib->set_fivepull(val);
            val = (int)((p_Cmd[19] << 8) + p_Cmd[20]);
            pullCalib->set_sixpull(val);
            val = (int)((p_Cmd[21] << 8) + p_Cmd[22]);
            pullCalib->set_sevenpull(val);
            val = (int)((p_Cmd[23] << 8) + p_Cmd[24]);
            pullCalib->set_eightpull(val);
            val = (int)((p_Cmd[25] << 8) + p_Cmd[26]);
            pullCalib->set_ninepull(val);
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x50)
        {
            ////打印命令调试

            //time_t t;
            //t = time(NULL);
            //tm tt;
            //localtime_s(&tt, &t);
            //log("./device.log", " ****************** tcp recv %d - len: %d - ", 1, p_Len);
            //for (int i = 0; i < p_Len; i++)
            //	log("./device.log", " %x", p_Cmd[i]);
            ////log("./device.log", " - type: %d cmdtype: %d cmd: %d", m_OwnType, firstCmd.cmdType, firstCmd.currentCmd);
            //log("./device.log", " time:%d/%d/%d %d:%d:%d\n", tt.tm_year + 1900, tt.tm_mon, tt.tm_mday, tt.tm_hour, tt.tm_min, tt.tm_sec);

            p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;

            int val = p_Cmd[9];
            p_ProtocolCmd.cableCarStatus.set_power(val);
            val = (int)((p_Cmd[10] << 24) + (p_Cmd[11] << 16) + (p_Cmd[12] << 8) + p_Cmd[13]);
            p_ProtocolCmd.cableCarStatus.set_meter(val);
            val = p_Cmd[14];
            p_ProtocolCmd.cableCarStatus.set_auto_lock_when_motor_stop(val);
            val = p_Cmd[15];
            p_ProtocolCmd.cableCarStatus.set_cable_lock(val);
            val = p_Cmd[16];
            //val = p_Cmd[17]; 预留
            p_ProtocolCmd.cableCarStatus.set_move(val);
            int valH = p_Cmd[18];
            int valL = p_Cmd[19];
            p_ProtocolCmd.cableCarStatus.set_auto_takeback(valH);
            p_ProtocolCmd.cableCarStatus.set_wheel_diameter(valL);
            val = p_Cmd[20];
            p_ProtocolCmd.cableCarStatus.set_cable(val);
            val = p_Cmd[21];
            p_ProtocolCmd.cableCarStatus.set_auto_takeback_gear(val);
            val = (int)((p_Cmd[22] << 8) + p_Cmd[23]);
            p_ProtocolCmd.cableCarStatus.set_cable_lock_status(val);
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x01)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 1)
                p_ProtocolCmd.cableCarStatus.set_power(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x02)
        {
            int val = (int)((p_Cmd[9] << 24) + (p_Cmd[10] << 16) + (p_Cmd[11] << 8) + p_Cmd[12]);
            p_ProtocolCmd.cableCarStatus.set_meter(val);
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x03)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 1)
                p_ProtocolCmd.cableCarStatus.set_auto_lock_when_motor_stop(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x04)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 2)
                p_ProtocolCmd.cableCarStatus.set_auto_takeback(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x05)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 4)
                p_ProtocolCmd.cableCarStatus.set_move(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x06)
        {
            int valH = p_Cmd[9];
            int valL = p_Cmd[10];
            if (valH >= 0 && valH <= 1)
            {
                p_ProtocolCmd.cableCarStatus.set_auto_takeback(valH);
                p_ProtocolCmd.cableCarStatus.set_wheel_diameter(valL);
            }
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x07)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 2)
                p_ProtocolCmd.cableCarStatus.set_auto_takeback(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        else if (cmdH == (uint8_t)0x2B && cmdL == (uint8_t)0x08)
        {
            int val = p_Cmd[9];
            if (val >= 0 && val <= 120)
                p_ProtocolCmd.cableCarStatus.set_auto_takeback_gear(val);
            else
                return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
    }
    else if (SlaveCode == 0x02 || SlaveCode == 0x05)
    {
        deviceType = (int)CmdDevice::DEVICE_CMD_CAR;
        p_ProtocolCmd.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.cableCarAttr.set_op(Srod::Device::OPERATION_TYPE::OP_GET);
        if (cmdH == (uint8_t)0x3B && cmdL == (uint8_t)0x50)
        {
            p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;

            unsigned int AirPressTop = (unsigned int)((p_Cmd[9] << 8) + p_Cmd[10]);
            p_ProtocolCmd.carStatus.set_pressure(AirPressTop);
            int pitch = (short)((p_Cmd[11] << 8) + p_Cmd[12]);
            p_ProtocolCmd.carStatus.set_pitch(pitch);
            int roll = (short)((p_Cmd[13] << 8) + p_Cmd[14]);
            p_ProtocolCmd.carStatus.set_roll(roll);
            int moveH = p_Cmd[15];
            //int MoveL = p_Cmd[16]; 预留
            p_ProtocolCmd.carStatus.set_move(moveH);
            int moveGear = p_Cmd[17];
            p_ProtocolCmd.carStatus.set_move_speed(moveGear);
            int turnGear = p_Cmd[18];
            p_ProtocolCmd.carStatus.set_turn_speed(turnGear);
            int liftHeight = (int)((p_Cmd[19] << 8) + p_Cmd[20]);
            p_ProtocolCmd.carStatus.set_lifter_height(liftHeight);
            unsigned int camera = p_Cmd[21];
            p_ProtocolCmd.carStatus.set_camera(camera);
            unsigned int autoTakeback = p_Cmd[22];
            p_ProtocolCmd.carStatus.set_auto_takeback(autoTakeback);
            unsigned int backLight = p_Cmd[23];
            p_ProtocolCmd.carStatus.set_back_lamp(backLight);
            unsigned int gps = p_Cmd[24];
            p_ProtocolCmd.carStatus.set_gps_lock(gps);
            unsigned int temperature = (unsigned int)((p_Cmd[25] << 8) + p_Cmd[26]);
            p_ProtocolCmd.carStatus.set_temperature(gps);
            unsigned int humidity = (unsigned int)((p_Cmd[27] << 8) + p_Cmd[28]);
            p_ProtocolCmd.carStatus.set_humidity(humidity);
            int cableLock = p_Cmd[29] & (uint8_t)0x01;
            p_ProtocolCmd.carStatus.set_cable_lock(cableLock);
            int cableError = p_Cmd[30] & (uint8_t)0x02;
            p_ProtocolCmd.carStatus.set_cable_lock_error(cableError);
            unsigned int AirPressSub = (unsigned int)((p_Cmd[31] << 8) + p_Cmd[32]);
            p_ProtocolCmd.carStatus.set_sub_lamp_pressure(AirPressSub);
            unsigned int AirPressLift = (unsigned int)((p_Cmd[33] << 8) + p_Cmd[34]);
            p_ProtocolCmd.carStatus.set_lifter_pressure(AirPressLift);
            unsigned int AirPressLow = (unsigned int)((p_Cmd[35] << 8) + p_Cmd[36]);
            p_ProtocolCmd.carStatus.set_cabin_pressure(AirPressLow);
            //电源电量，仅针对100B车体
            if (p_Len > 40)
            {
                unsigned int battery = p_Cmd[40];
                p_ProtocolCmd.carStatus.set_battery(battery);
            }

        }
        else if (cmdH == (uint8_t)0x5B && cmdL == (uint8_t)0x01)
        {
            int light = p_Cmd[9];
            //p_ProtocolCmd.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
            //p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_ASSIST_LIGHT);
            Srod::Device::CarAttribute* CarAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            CarAttr->set_assist_light(light);
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x22)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PRESSURE_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pressure_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x23)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_PITCH_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pitch_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x24)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_ROLL_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_roll_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x26)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_height_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x28)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_pressure_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x30)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
            tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_cabin_pressure_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x04)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LOW);
            Srod::Device::CarAttribute* carTempAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            carTempAttr->set_soft_version_low((char*)(p_Cmd + 9), totalLen - 2);
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x11)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_TOP);
            Srod::Device::CarAttribute* carTempAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            carTempAttr->set_soft_version_top((char*)(p_Cmd + 9), totalLen - 2);
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x12)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_LIFT);
            Srod::Device::CarAttribute* carTempAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            carTempAttr->set_soft_version_lift((char*)(p_Cmd + 9), totalLen - 2);
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x13)
        {
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_SOFT_VERSION_SUB);
            Srod::Device::CarAttribute* carTempAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            //carTempAttr->set_soft_version_sub((char*)(p_Cmd + 9), totalLen - 2);
        }
        else if (cmdH == (uint8_t)0x3A && cmdL == (uint8_t)0x14)
        {
            uint8_t temp[8] = { 0 };
            for (int i = 0; i < 8; i++)
                temp[i] = p_Cmd[9 + i];
            int64_t* mileage = (int64_t*)temp;
            p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTRIBUTE::CAR_ATTR_MILEAGE);
            Srod::Device::CarAttribute* carAttr = p_ProtocolCmd.carAttr.mutable_attribute();
            carAttr->set_car_mileage(*mileage);
        }
    }
    else if (SlaveCode == 0x03)
    {
        deviceType = (int)CmdDevice::DEVICE_CMD_PTZ;
        p_ProtocolCmd.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.ptzAttr.set_op(Srod::Device::OPERATION_TYPE::OP_GET);
        if (cmdH == (uint8_t)0x4B && cmdL == (uint8_t)0x50)
        {
            p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;

            int angleH = (short)((p_Cmd[9] << 8) + p_Cmd[10]);
            p_ProtocolCmd.ptzStatus.set_h_angle(angleH);
            int angleV = (short)((p_Cmd[11] << 8) + p_Cmd[12]);
            p_ProtocolCmd.ptzStatus.set_v_angle(angleV);
            int ptzPressLight = p_Cmd[13];
            p_ProtocolCmd.ptzStatus.set_pressure_lamp(ptzPressLight);
            unsigned int ptzPress = (unsigned int)((p_Cmd[14] << 8) + p_Cmd[15]);
            p_ProtocolCmd.ptzStatus.set_pressure(ptzPress);
            unsigned int zoom = (unsigned int)((p_Cmd[16] << 8) + p_Cmd[17]);
            p_ProtocolCmd.ptzStatus.set_zoom(zoom);
            int focus = p_Cmd[18];
            p_ProtocolCmd.ptzStatus.set_focus(focus);
            int laser = p_Cmd[19];
            p_ProtocolCmd.ptzStatus.set_laser(laser);
            int demist = p_Cmd[20];
            p_ProtocolCmd.ptzStatus.set_demist(demist);
            unsigned int move = (unsigned int)((p_Cmd[21] << 8) + p_Cmd[22]);
            p_ProtocolCmd.ptzStatus.set_move(move);
            int mainLight = p_Cmd[23];
            p_ProtocolCmd.ptzStatus.set_main_lamp(mainLight);
            int subLight = p_Cmd[24];
            p_ProtocolCmd.ptzStatus.set_sub_lamp(subLight);
            int speedV = p_Cmd[25];
            p_ProtocolCmd.ptzStatus.set_v_speed(speedV);
            int speedH = p_Cmd[26];
            p_ProtocolCmd.ptzStatus.set_h_speed(speedH);
        }
        else if (cmdH == (uint8_t)0x4A && cmdL == (uint8_t)0x22)
        {
            p_ProtocolCmd.ptzAttr.set_type(Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_PRESSURE_CALIBRATING);
            tempCalib = p_ProtocolCmd.ptzAttr.mutable_attribute()->mutable_pressure_calibrating();
            goto CALIBRATION;
        }
        else if (cmdH == (uint8_t)0x4A && cmdL == (uint8_t)0x04)
        {
            p_ProtocolCmd.ptzAttr.set_type(Srod::Device::PTZ_ATTRIBUTE::PTZ_ATTR_SOFT_VERSION);
            Srod::Device::PtzAttribute* ptzAttr = p_ProtocolCmd.ptzAttr.mutable_attribute();
            ptzAttr->set_soft_version((char*)(p_Cmd + 9), totalLen - 2);
        }
    }
    else if (SlaveCode == 0x07)
    {

    }

    return Srod::Error::SROD_ERR_SUCCESS;
CALIBRATION:
    {
        return PraseCalibrationParam(deviceType, tempCalib, p_Cmd);
    }
}

int DigitalProtocolParser::SerializeCableCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint16_t FuncCode = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CABLE_CAR_CTRL_POWER_OFF:
        case Srod::Device::CABLE_CAR_CTRL_POWER_ON:
            {
                FuncCode = 0x2C01;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_CLEAR_METER:
            {
                FuncCode = 0x2C02;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_MOVE_STOP:
        case Srod::Device::CABLE_CAR_CTRL_MOVE_FORWARD:
        case Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD:
        case Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT:
        case Srod::Device::CABLE_CAR_CTRL_MOVE_RIGHT:
            {
                FuncCode = 0x2C05;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_STOP_AUTO_TAKEBACK:
        case Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK:
            {
                FuncCode = 0x2C06;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_STOP:
        case Srod::Device::CABLE_CAR_CTRL_RELEASE:
        case Srod::Device::CABLE_CAR_CTRL_TAKEBACK:
            {
                FuncCode = 0x2C07;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR:
            {
                FuncCode = 0x2C08;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_ELECTRIC:
            {
                FuncCode = 0x2C09;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_SET_PULL:
            {
                FuncCode = 0x2C0A;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_LOCK_OFF:
        case Srod::Device::CABLE_CAR_CTRL_LOCK_ON:
            {
                FuncCode = 0x2D01;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_LOCK_ON_TIME:
            {
                FuncCode = 0x2D04;
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCtrlCmd(p_ProtocolCmd, CmdDevice::DEVICE_CMD_CABLECAR, FuncCode, p_Cmd);
        p_TimeoutOut = 300;
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CABLE_CAR_ATTR_MANUFACTURER:
        case Srod::Device::CABLE_CAR_ATTR_PRODUCT_MODEL:
        case Srod::Device::CABLE_CAR_ATTR_PRODUCT_ID:
        case Srod::Device::CABLE_CAR_ATTR_HARD_VERSION:
        case Srod::Device::CABLE_CAR_ATTR_DEVICE_GROUP_CODE:
        case Srod::Device::CABLE_CAR_ATTR_TIME:
        case Srod::Device::CABLE_CAR_ATTR_LIMIT_CURRENT:
            break;

        case Srod::Device::CABLE_CAR_ATTR_SOFT_VERSION:
            {
                uint16_t FuncCode = 0x2A04;
                uint8_t nValue = 0;
                int valLen = 1;
                nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
                break;
            }
        case Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING:
            {
                uint16_t FuncCode = 0x2A13;
                int op = p_ProtocolCmd.cableCarAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    uint8_t nValue = 0;
                    int valLen = 1;
                    nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[20] = { 0 };
                    SerializeCalibrationParam(p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_meter_calibrating(), pValue, 20);
                    nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_SET_REQ, FuncCode, pValue, 20, p_Cmd);
                    break;
                }
            }
        case Srod::Device::CABLE_CAR_ATTR_ELE:
            {
                uint16_t FuncCode = 0x2C09;
                uint8_t nValue = 0;
                int valLen = 0;
                nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
                break;
            }
        case Srod::Device::CABLE_CAR_ATTR_PULL:
            {
                uint16_t FuncCode = 0x2C0a;
                uint8_t nValue = 0;
                int valLen = 0;
                nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
                break;

            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        p_TimeoutOut = 300;
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        uint16_t FuncCode = 0x2B50;
        uint8_t nValue = 0;
        int valLen = 1;
        nLen = BuildCmd(NET_PACK_SLAVE_CABLE, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
        p_TimeoutOut = 100;
    }
    return nLen;
}

int DigitalProtocolParser::SerializeCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint16_t FuncCode = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CAR_CTRL_MOVE_STOP:
        case Srod::Device::CAR_CTRL_MOVE_FORWARD:
        case Srod::Device::CAR_CTRL_MOVE_BACKWARD:
        case Srod::Device::CAR_CTRL_MOVE_LEFT:
        case Srod::Device::CAR_CTRL_MOVE_RIGHT:
            {
                FuncCode = 0x3C04;
                break;
            }
        case Srod::Device::CAR_CTRL_MOVE_AUTO:
            {
                FuncCode = 0x3C05;
                break;
            }
        case Srod::Device::CAR_CTRL_ILFTER_STOP:
        case Srod::Device::CAR_CTRL_ILFTER_DOWN:
        case Srod::Device::CAR_CTRL_ILFTER_UP:
            {
                FuncCode = 0x3C07;
                break;
            }
        case Srod::Device::CAR_CTRL_CAMERA_SWITCH:
            {
                FuncCode = 0x3C08;
                break;
            }
        case Srod::Device::CAR_CTRL_TAKEBACK_SYN_WITH_CAR:
        case Srod::Device::CAR_CTRL_STOP_TAKEBACK_SYN_WITH_CAR:
            {
                FuncCode = 0x3C09;
                break;
            }
        case Srod::Device::CAR_CTRL_BACK_LAMP:
            {
                FuncCode = 0x3C0A;
                break;
            }
        case Srod::Device::CAR_CTRL_GPS:
            {
                FuncCode = 0x3C0B;
                break;
            }
        case Srod::Device::CAR_CTRL_SUB_LAMP:
            {
                FuncCode = 0x5C01;
                break;
            }
        case Srod::Device::CAR_CTRL_LOCK_OFF:
        case Srod::Device::CAR_CTRL_LOCK_ON:
            {
                FuncCode = 0x3D01;
                break;
            }
        case Srod::Device::CAR_CTRL_LOCK_ON_TIME:
            {
                FuncCode = 0x3D04;
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCtrlCmd(p_ProtocolCmd, CmdDevice::DEVICE_CMD_CAR, FuncCode, p_Cmd);
        p_TimeoutOut = 300;
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        uint16_t FuncCode = 0;
        Srod::Device::CalibratingParam* pCalibData = nullptr;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CAR_ATTR_MANUFACTURER:
        case Srod::Device::CAR_ATTR_PRODUCT_MODEL:
        case Srod::Device::CAR_ATTR_PRODUCT_ID:
        case Srod::Device::CAR_ATTR_HARD_VERSION:
        case Srod::Device::CAR_ATTR_DEVICE_GROUP_CODE:
        case Srod::Device::CAR_ATTR_TIME:
        case Srod::Device::CAR_ATTR_WHEEL_DIAMETER:
        case Srod::Device::CAR_ATTR_SOFT_VERSION_SUB:
        case Srod::Device::CAR_ATTR_SUB_LAMP_PRESSURE_CALIBRATING:
        case Srod::Device::CAR_ATTR_SPEED_CALIBRATING:
            break;

        case Srod::Device::CAR_ATTR_SOFT_VERSION_TOP:
            {
                FuncCode = 0x3A11;
                goto GETHANDLE;
                break;
            }
        case Srod::Device::CAR_ATTR_SOFT_VERSION_LOW:
            {
                FuncCode = 0x3A04;
                goto GETHANDLE;
                break;
            }
        case Srod::Device::CAR_ATTR_SOFT_VERSION_LIFT:
            {
                FuncCode = 0x3A12;
                goto GETHANDLE;
                break;
            }
        //升降设置0点
        case Srod::Device::CAR_ATTR_SET_LIFT_ZREO:
            {
                FuncCode = 0x3A15;
                uint8_t value = 0;
                nLen = BuildCmd(NET_PACK_SLAVE_CAR, NET_PACK_CODE_SET_REQ, FuncCode, &value, 1, p_Cmd);
                p_TimeoutOut = 300;
                return nLen;
                break;
            }
        //上舱气压标定
        case Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING:
            {
                FuncCode = 0x3A22;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pressure_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING:
            {
                FuncCode = 0x3A30;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_cabin_pressure_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING:
            {
                FuncCode = 0x3A28;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_pressure_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_PITCH_CALIBRATING:
            {
                FuncCode = 0x3A23;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pitch_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_ROLL_CALIBRATING:
            {
                FuncCode = 0x3A24;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_roll_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING:
            {
                FuncCode = 0x3A26;
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_height_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        case Srod::Device::CAR_ATTR_ASSIST_LIGHT:
            {
                FuncCode = 0x5B01;
                goto GETHANDLE;
                break;
            }

        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }

GETHANDLE:
        {
            uint8_t nValue = 0;
            int valLen = 1;
            nLen = BuildCmd(NET_PACK_SLAVE_CAR, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
            p_TimeoutOut = 300;
            return nLen;
        }
SETHANDLE:
        {
            uint8_t pValue[16] = { 0 };
            SerializeCalibrationParam(pCalibData, pValue, 16);
            nLen = BuildCmd(NET_PACK_SLAVE_CAR, NET_PACK_CODE_SET_REQ, FuncCode, pValue, 16, p_Cmd);
            p_TimeoutOut = 300;
            return nLen;
        }
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        uint16_t FuncCode = 0x3B50;
        uint8_t nValue = 0;
        int valLen = 1;
        nLen = BuildCmd(NET_PACK_SLAVE_CAR, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
        p_TimeoutOut = 100;
    }
    return nLen;
}

int DigitalProtocolParser::SerializePtz(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint16_t FuncCode = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::PTZ_CTRL_STOP:
        case Srod::Device::PTZ_CTRL_UP:
        case Srod::Device::PTZ_CTRL_DOWN:
        case Srod::Device::PTZ_CTRL_LEFT:
        case Srod::Device::PTZ_CTRL_RIGHT:
        case Srod::Device::PTZ_CTRL_LEFT_UP:
        case Srod::Device::PTZ_CTRL_LEFT_DOWN:
        case Srod::Device::PTZ_CTRL_RIGHT_UP:
        case Srod::Device::PTZ_CTRL_RIGHT_DOWN:
        case Srod::Device::PTZ_CTRL_ROTATE360:
        case Srod::Device::PTZ_CTRL_RESET:
            {
                FuncCode = 0x4C09;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_CENTER:
            {
                FuncCode = 0x4C03;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_HANGLE:
            {
                FuncCode = 0x4C01;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_VANGLE:
            {
                FuncCode = 0x4C02;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_VSPEED:
            {
                FuncCode = 0x4C0C;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_HSPEED:
            {
                FuncCode = 0x4C0D;
                break;
            }
        case Srod::Device::PTZ_CTRL_ZOOM_STOP:
        case Srod::Device::PTZ_CTRL_ZOOM_IN:
        case Srod::Device::PTZ_CTRL_ZOOM_OUT:
        case Srod::Device::PTZ_CTRL_FOUCS_STOP:
        case Srod::Device::PTZ_CTRL_FOUCS_AUTO:
        case Srod::Device::PTZ_CTRL_FOUCS_MANUAL:
        case Srod::Device::PTZ_CTRL_FOUCS_NEAR:
        case Srod::Device::PTZ_CTRL_FOUCS_FAR:
            {
                FuncCode = 0x4C05;
                break;
            }
        case Srod::Device::PTZ_CTRL_DEMIST_ON:
        case Srod::Device::PTZ_CTRL_DEMIST_OFF:
            {
                FuncCode = 0x4C08;
                break;
            }
        case Srod::Device::PTZ_CTRL_LASER_ON:
        case Srod::Device::PTZ_CTRL_LASER_OFF:
            {
                FuncCode = 0x4C07;
                break;
            }
        case Srod::Device::PTZ_CTRL_MAIN_LAMP:
            {
                FuncCode = 0x4C0A;
                break;
            }
        case Srod::Device::PTZ_CTRL_SUB_LAMP:
            {
                FuncCode = 0x4C0B;
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCtrlCmd(p_ProtocolCmd, CmdDevice::DEVICE_CMD_PTZ, FuncCode, p_Cmd);
        p_TimeoutOut = 300;
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        uint16_t FuncCode = 0;
        Srod::Device::CalibratingParam* pCalibData = nullptr;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::PTZ_ATTR_ALL:
        case Srod::Device::PTZ_ATTR_MANUFACTURER:
        case Srod::Device::PTZ_ATTR_PRODUCT_MODEL:
        case Srod::Device::PTZ_ATTR_PRODUCT_ID:
        case Srod::Device::PTZ_ATTR_HARD_VERSION:
        case Srod::Device::PTZ_ATTR_DEVICE_GROUP_CODE:
        case Srod::Device::PTZ_ATTR_TIME:
            break;

        case Srod::Device::PTZ_ATTR_SOFT_VERSION:
            {
                FuncCode = 0x4A04;
                goto GETHANDLE;
                break;
            }
        //机头气压标定
        case Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING:
            {
                FuncCode = 0x4A22;
                int op = p_ProtocolCmd.ptzAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                    goto GETHANDLE;
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    pCalibData = p_ProtocolCmd.ptzAttr.mutable_attribute()->mutable_pressure_calibrating();
                    goto SETHANDLE;
                }
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
GETHANDLE:
        {
            uint8_t nValue = 0;
            int valLen = 1;
            nLen = BuildCmd(NET_PACK_SLAVE_PTZ, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
            p_TimeoutOut = 300;
            return nLen;
        }
SETHANDLE:
        {
            uint8_t pValue[20] = { 0 };
            SerializeCalibrationParam(pCalibData, pValue, 16);
            nLen = BuildCmd(NET_PACK_SLAVE_PTZ, NET_PACK_CODE_SET_REQ, FuncCode, pValue, 16, p_Cmd);
            p_TimeoutOut = 300;
            return nLen;
        }
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        uint16_t FuncCode = 0x4B50;
        uint8_t nValue = 0;
        int valLen = 1;
        nLen = BuildCmd(NET_PACK_SLAVE_PTZ, NET_PACK_CODE_GET_REQ, FuncCode, &nValue, valLen, p_Cmd);
        p_TimeoutOut = 100;
    }
    return nLen;
}

//int DigitalProtocolParser::SerializeJoystick(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd)
//{
//    return 0;
//}

int DigitalProtocolParser::BuildCmd(uint8_t p_SlaveCode, uint8_t p_cmdCode, uint16_t p_FuncCode, uint8_t* p_value, int p_valueLen, uint8_t* p_Cmd)
{
    uint8_t tempCmd[128] = { 0 };
    uint8_t FuncH = (p_FuncCode >> 8 ) & 255; //高两位
    uint8_t FuncL = p_FuncCode & 255;  //低两位
    tempCmd[0] = (uint8_t)0xF1;
    tempCmd[1] = p_SlaveCode;
    tempCmd[2] = p_cmdCode;
    tempCmd[3] = p_valueLen + 3;
    //tempCmd[3] = p_valueLen + 3;
    tempCmd[4] = p_valueLen + 2;
    tempCmd[5] = FuncH;
    tempCmd[6] = FuncL;
    for (int i = 0; i < p_valueLen; i++)
        tempCmd[i + 7] = p_value[i];
    uint16_t crc16 = DigitalProtocol::crc16CcittFalse(tempCmd, 7 + p_valueLen);
    uint8_t crc16H = (crc16 >> 8 ) & 255;
    uint8_t crc16L = crc16 & 255;
    tempCmd[7 + p_valueLen] = crc16H;
    tempCmd[8 + p_valueLen] = crc16L;
    int cmdLen = DigitalProtocol::EscapeSendCmd(tempCmd, 9 + p_valueLen);
    p_Cmd[0] = (uint8_t)0xAA;
    p_Cmd[1] = (uint8_t)0xAA;
    memcpy(p_Cmd + 2, tempCmd, cmdLen);
    p_Cmd[cmdLen + 2] = (uint8_t)0xAA;
    return cmdLen + 3;
}

int DigitalProtocolParser::SerializeCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd, int p_Len)
{
    if (p_Len <= 0 || p_CalibData == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    if (p_Len == 20)
    {
        int measureH = p_CalibData->measure_high();
        p_Cmd[0] = (measureH >> 24) & 0xFF;
        p_Cmd[1] = (measureH >> 16) & 0xFF;
        p_Cmd[2] = (measureH >> 8) & 0xFF;
        p_Cmd[3] = measureH & 0xFF;
        int calibratingH = p_CalibData->calibrating_high();
        p_Cmd[4] = (calibratingH >> 8) & 0xFF;
        p_Cmd[5] = calibratingH & 0xFF;
        int alarmH = p_CalibData->alarm_high();
        p_Cmd[6] = (alarmH >> 8) & 0xFF;
        p_Cmd[7] = alarmH & 0xFF;
        int limitH = p_CalibData->limit_high();
        p_Cmd[8] = (limitH >> 8) & 0xFF;
        p_Cmd[9] = limitH & 0xFF;
        int measureL = p_CalibData->measure_low();
        p_Cmd[10] = (measureL >> 24) & 0xFF;
        p_Cmd[11] = (measureL >> 16) & 0xFF;
        p_Cmd[12] = (measureL >> 8) & 0xFF;
        p_Cmd[13] = measureL & 0xFF;
        int calibratingL = p_CalibData->calibrating_low();
        p_Cmd[14] = (calibratingL >> 8) & 0xFF;
        p_Cmd[15] = calibratingL & 0xFF;
        int alarmL = p_CalibData->alarm_low();
        p_Cmd[16] = (alarmL >> 8) & 0xFF;
        p_Cmd[17] = alarmL & 0xFF;
        int limitL = p_CalibData->limit_low();
        p_Cmd[18] = (limitL >> 8) & 0xFF;
        p_Cmd[19] = limitL & 0xFF;
    }
    else if (p_Len == 16)
    {
        int measureH = p_CalibData->measure_high();
        p_Cmd[0] = (measureH >> 8) & 0xFF;
        p_Cmd[1] = measureH & 0xFF;
        int calibratingH = p_CalibData->calibrating_high();
        p_Cmd[2] = (calibratingH >> 8) & 0xFF;
        p_Cmd[3] = calibratingH & 0xFF;
        int alarmH = p_CalibData->alarm_high();
        p_Cmd[4] = (alarmH >> 8) & 0xFF;
        p_Cmd[5] = alarmH & 0xFF;
        int limitH = p_CalibData->limit_high();
        p_Cmd[6] = (limitH >> 8) & 0xFF;
        p_Cmd[7] = limitH & 0xFF;
        int measureL = p_CalibData->measure_low();
        p_Cmd[8] = (measureL >> 8) & 0xFF;
        p_Cmd[9] = measureL & 0xFF;
        int calibratingL = p_CalibData->calibrating_low();
        p_Cmd[10] = (calibratingL >> 8) & 0xFF;
        p_Cmd[11] = calibratingL & 0xFF;
        int alarmL = p_CalibData->alarm_low();
        p_Cmd[12] = (alarmL >> 8) & 0xFF;
        p_Cmd[13] = alarmL & 0xFF;
        int limitL = p_CalibData->limit_low();
        p_Cmd[14] = (limitL >> 8) & 0xFF;
        p_Cmd[15] = limitL & 0xFF;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DigitalProtocolParser::PraseCalibrationParam(int p_type, Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd)
{
    if (p_CalibData == nullptr || p_Cmd == nullptr)
        return Srod::Error::SROD_ERR_SUCCESS;
    if (p_type == (int)CmdDevice::DEVICE_CMD_CABLECAR)
    {
        int val = (int)((p_Cmd[9] << 24) + (p_Cmd[10] << 16) + (p_Cmd[11] << 8) + p_Cmd[12]);
        p_CalibData->set_measure_high(val);
        val = (short)((p_Cmd[13] << 8) + p_Cmd[14]);
        p_CalibData->set_calibrating_high(val);
        val = (short)((p_Cmd[15] << 8) + p_Cmd[16]);
        p_CalibData->set_alarm_high(val);
        val = (short)((p_Cmd[17] << 8) + p_Cmd[18]);
        p_CalibData->set_limit_high(val);
        val = (int)((p_Cmd[19] << 24) + (p_Cmd[20] << 16) + (p_Cmd[21] << 8) + p_Cmd[22]);
        p_CalibData->set_measure_low(val);
        val = (short)((p_Cmd[23] << 8) + p_Cmd[24]);
        p_CalibData->set_calibrating_low(val);
        val = (short)((p_Cmd[25] << 8) + p_Cmd[26]);
        p_CalibData->set_alarm_low(val);
        val = (short)((p_Cmd[27] << 8) + p_Cmd[28]);
        p_CalibData->set_limit_low(val);
    }
    else
    {
        int val = (short)((p_Cmd[9] << 8) + p_Cmd[10]);
        p_CalibData->set_measure_high(val);
        val = (short)((p_Cmd[11] << 8) + p_Cmd[12]);
        p_CalibData->set_calibrating_high(val);
        val = (short)((p_Cmd[13] << 8) + p_Cmd[14]);
        p_CalibData->set_alarm_high(val);
        val = (short)((p_Cmd[15] << 8) + p_Cmd[16]);
        p_CalibData->set_limit_high(val);
        val = (short)((p_Cmd[17] << 8) + p_Cmd[18]);
        p_CalibData->set_measure_low(val);
        val = (short)((p_Cmd[19] << 8) + p_Cmd[20]);
        p_CalibData->set_calibrating_low(val);
        val = (short)((p_Cmd[21] << 8) + p_Cmd[22]);
        p_CalibData->set_alarm_low(val);
        val = (short)((p_Cmd[23] << 8) + p_Cmd[24]);
        p_CalibData->set_limit_low(val);
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DigitalProtocolParser::BuildCtrlCmd(CmdStruct p_ProtocolCmd, CmdDevice p_Device, uint16_t p_FuncCode, uint8_t* p_Cmd)
{
    int valLen = 0;
    google::protobuf::RepeatedField<google::protobuf::int32> val;
    uint8_t slaveCode = 0;
    if (p_Device == CmdDevice::DEVICE_CMD_CABLECAR)
    {
        valLen = p_ProtocolCmd.cableCarCtrl.params_size();
        val = p_ProtocolCmd.cableCarCtrl.params();
        slaveCode = NET_PACK_SLAVE_CABLE;
    }
    else if (p_Device == CmdDevice::DEVICE_CMD_CAR)
    {
        valLen = p_ProtocolCmd.carCtrl.params_size();
        val = p_ProtocolCmd.carCtrl.params();
        slaveCode = NET_PACK_SLAVE_CAR;
    }
    else if (p_Device == CmdDevice::DEVICE_CMD_PTZ)
    {
        valLen = p_ProtocolCmd.ptzCtrl.params_size();
        val = p_ProtocolCmd.ptzCtrl.params();
        slaveCode = NET_PACK_SLAVE_PTZ;
    }
    uint8_t* pValue = new uint8_t[valLen];
    for (int i = 0; i < valLen; i++)
    {
        const google::protobuf::int32 value = val.at(i);
        pValue[i] = value;
    }

    int nLen = BuildCmd(slaveCode, NET_PACK_CODE_SET_REQ, p_FuncCode, pValue, valLen, p_Cmd);
    delete[] pValue;
    return nLen;
}
