#include "AnalogProtocolParser.h"
#include "SrodCallBackType.pb.h"

AnalogProtocolParser::AnalogProtocolParser()
{
}

int AnalogProtocolParser::Serialize(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_Len, int& p_LenOut, int& p_TimeoutOut)
{
    if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_CABLECAR)
        p_Len = SerializeCableCar(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    else if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_CAR)
        p_Len = SerializeCar(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    else if (p_ProtocolCmd.cmdDevice == CmdDevice::DEVICE_CMD_PTZ)
        p_Len = SerializePtz(p_ProtocolCmd, p_Cmd, p_LenOut, p_TimeoutOut);
    return p_Len;
}

int AnalogProtocolParser::Parse(CmdStruct& p_ProtocolCmd, uint8_t* p_Cmd, int p_Len)
{
    if (strstr((char*)p_Cmd, "OK") != NULL)
        return Srod::Error::SROD_ERR_SUCCESS;

    Srod::Device::CalibratingParam* tempCalib = nullptr;
    int callbackType = 0;
    //收线车计米查询
    if (p_Cmd[0] == (uint8_t)0x92 && p_Cmd[1] == (uint8_t)0x03
            && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x1F && p_Len >= 9)
    {
        uint8_t SrcCrc = p_Cmd[8];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 8))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;
        p_ProtocolCmd.cableCarStatus.set_meter((int)((p_Cmd[4] << 24) + (p_Cmd[5] << 16) + (p_Cmd[6] << 8) + p_Cmd[7]));
        return Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_STATUS;
    }
    //收线车计米标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x03
             && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x0E && p_Len >= 24)
    {
        uint8_t SrcCrc = p_Cmd[24];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 24))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.cableCarAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING);
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_ATTRIBUTE;
        tempCalib = p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_meter_calibrating();
        PraseMeterCalibrationParam(tempCalib, p_Cmd);
        return callbackType;
    }
    //收线车软件版本
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x03
             && p_Cmd[2] == (uint8_t)0 && p_Cmd[3] == (uint8_t)0x49 && p_Len >= 7)
    {
        uint8_t SrcCrc = p_Cmd[6];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 6))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.cableCarAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.cableCarAttr.set_type(Srod::Device::CABLE_CAR_ATTR_SOFT_VERSION);
        p_ProtocolCmd.cableCarAttr.mutable_attribute()->set_soft_version((char*)(p_Cmd + 4), 2);
        return Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_ATTRIBUTE;
    }
    //小车复合查询
    if (p_Cmd[0] == (uint8_t)0x92 && p_Cmd[1] == (uint8_t)0x02
            && p_Cmd[2] == (uint8_t)0x01 && p_Cmd[3] == (uint8_t)0x0F && p_Len >= 17)
    {
        uint8_t SrcCrc = p_Cmd[16];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 16))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;
        p_ProtocolCmd.carStatus.set_cabin_pressure((uint16_t)((p_Cmd[4] << 8) + p_Cmd[5]));
        p_ProtocolCmd.carStatus.set_pitch((short)((p_Cmd[6] << 8) + p_Cmd[7]));
        p_ProtocolCmd.carStatus.set_roll((short)((p_Cmd[8] << 8) + p_Cmd[9]));
        p_ProtocolCmd.carStatus.set_temperature((uint16_t)((p_Cmd[10] << 8) + p_Cmd[11]));
        //p_ProtocolCmd.carStatus.set_pitch((uint16_t)((p_Cmd[12] << 8) + p_Cmd[13]));
        p_ProtocolCmd.carStatus.set_lifter_height((uint16_t)((p_Cmd[14] << 8) + p_Cmd[15]));
        return Srod::CallBackType::SROD_CB_TYPE::CB_CAR_STATUS;
    }
    //小车版本号查询
    else if (p_Cmd[0] == (uint8_t)0x92 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0 && p_Cmd[3] == (uint8_t)0x45 && p_Len >= 7)
    {
        uint8_t SrcCrc = p_Cmd[6];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 6))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_SOFT_VERSION_LOW);
        p_ProtocolCmd.carAttr.mutable_attribute()->set_soft_version_low((char*)(p_Cmd + 4), 2);
        return Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
    }
    //小车ID查询
    else if (p_Cmd[0] == (uint8_t)0x92 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0x10 && p_Cmd[3] == (uint8_t)0 && p_Len >= 17)
    {
        uint8_t SrcCrc = p_Cmd[16];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 16))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_PRODUCT_ID);
        p_ProtocolCmd.carAttr.mutable_attribute()->set_product_id((char*)(p_Cmd + 4), 2);
        return Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
    }
    //小车气压标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x0E && p_Len >= 21)
    {
        uint8_t SrcCrc = p_Cmd[20];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
        tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_cabin_pressure_calibrating();
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
        goto CALIBRATION;
    }
    //小车前后倾角标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x1E && p_Len >= 21)
    {
        uint8_t SrcCrc = p_Cmd[20];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_PITCH_CALIBRATING);
        tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pitch_calibrating();
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
        goto CALIBRATION;
    }
    //小车左右倾角标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x2E && p_Len >= 21)
    {
        uint8_t SrcCrc = p_Cmd[20];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_ROLL_CALIBRATING);
        tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_roll_calibrating();
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
        goto CALIBRATION;
    }
    ////小车温度标定
    //else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
    //  && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x3E)
    //{
    //  uint8_t SrcCrc = p_Cmd[20];
    //  if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
    //    return -1;
    //  p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    //  p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
    //  p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
    //  tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_cabin_pressure_calibrating();
    //  callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
    //  goto CALIBRATION;
    //}
    ////小车电压标定
    //else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
    //  && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x4E)
    //{
    //  uint8_t SrcCrc = p_Cmd[20];
    //  if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
    //    return -1;
    //  p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    //  p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
    //  p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_PITCH_CALIBRATING);
    //  tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pitch_calibrating();
    //  callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
    //  goto CALIBRATION;
    //}
    //小车升降高度标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x02
             && p_Cmd[2] == (uint8_t)0x20 && p_Cmd[3] == (uint8_t)0x5E && p_Len >= 21)
    {
        uint8_t SrcCrc = p_Cmd[20];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.carAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.carAttr.set_type(Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING);
        tempCalib = p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_height_calibrating();
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
        goto CALIBRATION;
    }
    //云台版本号查询
    else if (p_Cmd[0] == (uint8_t)0x92 && p_Cmd[1] == (uint8_t)0x01
             && p_Cmd[2] == (uint8_t)0 && p_Cmd[3] == (uint8_t)0x41 && p_Len >= 7)
    {
        uint8_t SrcCrc = p_Cmd[6];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 6))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.ptzAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.ptzAttr.set_type(Srod::Device::PTZ_ATTR_SOFT_VERSION);
        p_ProtocolCmd.ptzAttr.mutable_attribute()->set_soft_version((char*)(p_Cmd + 4), 2);
        return Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_ATTRIBUTE;
    }
    //云台ID查询
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x01
             && p_Cmd[2] == (uint8_t)0x10 && p_Cmd[3] == (uint8_t)0 && p_Len >= 17)
    {
        uint8_t SrcCrc = p_Cmd[16];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 16))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.ptzAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.ptzAttr.set_type(Srod::Device::PTZ_ATTR_PRODUCT_ID);
        p_ProtocolCmd.ptzAttr.mutable_attribute()->set_product_id((char*)(p_Cmd + 4), 2);
        return Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_ATTRIBUTE;
    }
    //云台气压标定
    else if (p_Cmd[0] == (uint8_t)0x93 && p_Cmd[1] == (uint8_t)0x01
             && p_Cmd[2] == (uint8_t)0x21 && p_Cmd[3] == (uint8_t)0x0E && p_Len >= 21)
    {
        uint8_t SrcCrc = p_Cmd[20];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 20))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
        p_ProtocolCmd.ptzAttr.set_op(Srod::Device::OP_GET);
        p_ProtocolCmd.ptzAttr.set_type(Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING);
        tempCalib = p_ProtocolCmd.ptzAttr.mutable_attribute()->mutable_pressure_calibrating();
        callbackType = Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_ATTRIBUTE;
        goto CALIBRATION;
    }
    //云台状态 1090F机头
    else if (p_Cmd[0] == (uint8_t)0x94 && p_Cmd[1] == (uint8_t)0x01
             && p_Cmd[2] == (uint8_t)0 && p_Cmd[3] == (uint8_t)0x6A && p_Len >= 17)
    {
        uint8_t SrcCrc = p_Cmd[16];
        if (SrcCrc != CalcCRC8((uint8_t*)p_Cmd, 16))
            return -1;
        p_ProtocolCmd.cmdType = CmdType::DEVICE_CMD_STATUS;
        p_ProtocolCmd.ptzStatus.set_pressure((uint16_t)((p_Cmd[4] << 8) + p_Cmd[5]));
        p_ProtocolCmd.ptzStatus.set_zoom((uint16_t)((p_Cmd[6] << 8) + p_Cmd[7]) / 1000);
        p_ProtocolCmd.ptzStatus.set_v_angle((short)((p_Cmd[8] << 8) + p_Cmd[9]));
        p_ProtocolCmd.ptzStatus.set_h_angle((short)((p_Cmd[10] << 8) + p_Cmd[11]));
        p_ProtocolCmd.ptzStatus.set_v_speed(p_Cmd[12]);
        p_ProtocolCmd.ptzStatus.set_h_speed(p_Cmd[13]);
        p_ProtocolCmd.ptzStatus.set_main_lamp(p_Cmd[14]);
        p_ProtocolCmd.ptzStatus.set_sub_lamp(p_Cmd[15]);
        //p_ProtocolCmd.ptzStatus.set_demist(p_Cmd[14]);
        //p_ProtocolCmd.ptzStatus.set_laser(p_Cmd[15]);
        return Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_STATUS;
    }
    return Srod::Error::SROD_ERR_UNKNOWN;
CALIBRATION:
    {
        PraseCalibrationParam(tempCalib, p_Cmd);
        return callbackType;
    }
}

int AnalogProtocolParser::SerializeCableCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint8_t Value1 = (uint8_t)0x82;
        uint8_t Value2 = (uint8_t)0xA1;
        uint8_t Value3 = 0;
        uint8_t Value4 = 0;
        int8_t Value5 = 0;
        uint8_t Value6 = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CABLE_CAR_CTRL_POWER_OFF:
        case Srod::Device::CABLE_CAR_CTRL_POWER_ON:
            {
                Value4 = (uint8_t)0x23;
                Value6 = (uint8_t)p_ProtocolCmd.cableCarCtrl.params(0);
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_CLEAR_METER:
            {
                Value2 = (uint8_t)0x03;
                Value4 = (uint8_t)0x22;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_MOVE_STOP:
            {
                Value4 = (uint8_t)0xD3;
                //Value4 = (uint8_t)0x14;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_MOVE_FORWARD:
            {
                int gear = p_ProtocolCmd.cableCarCtrl.params(1) * 14;
                if (gear >= 70)
                    gear++;
                Value4 = (uint8_t)0xD3;
                Value5 = (uint8_t)(gear);
                Value6 = (uint8_t)0x1E;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD:
            {
                uint8_t gear = p_ProtocolCmd.cableCarCtrl.params(1);
                if (gear < 5)
                    Value5 = (uint8_t)(256 - gear * 14);
                else
                    Value5 = (uint8_t)(255 - gear * 14);
                Value4 = (uint8_t)0xD3;
                Value6 = (uint8_t)0x1E;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT:
        case Srod::Device::CABLE_CAR_CTRL_MOVE_RIGHT:
            {
                int val = p_ProtocolCmd.cableCarCtrl.params(1) * 26;
                if (val > 255)
                    val = 255;
                //由于模拟版本1挡微小，1挡改2挡，2挡改2.5挡
                if (val == 26)
                    val = 53;
                if (val == 52)
                    val = 65;
                Value4 = (uint8_t)0x14;
                Value5 = (uint8_t)val;
                if (p_ProtocolCmd.currentCmd == Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT)
                    Value6 = (uint8_t)0x01;
                else
                    Value6 = (uint8_t)0x02;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_STOP_AUTO_TAKEBACK:
            {
                Value4 = (uint8_t)0xD6;
                Value5 = (uint8_t)p_ProtocolCmd.cableCarCtrl.params(1);
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK:
            {
                //0:230mm轮 1 : 210mm轮 2 : 200mm轮 3 : 180mm轮 4 : 130mm轮 5 : 85mm轮 6 : 100mm轮 7 : 95mm轮
                Value4 = (uint8_t)0xD6;
                Value5 = (uint8_t)p_ProtocolCmd.cableCarCtrl.params(1);
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::CABLE_CAR_CTRL_STOP:
        case Srod::Device::CABLE_CAR_CTRL_RELEASE:
        case Srod::Device::CABLE_CAR_CTRL_TAKEBACK:
            {
                int val = p_ProtocolCmd.cableCarCtrl.params(0);
                Value4 = (uint8_t)0xD5;
                if (val == 0)
                {
                    Value5 = 0;
                    Value6 = 0;
                }
                else if (val == 1)
                {
                    Value5 = (uint8_t)0x2D;
                    Value6 = (uint8_t)0x0F;
                }
                else if (val == 2)
                {
                    Value5 = (uint8_t)0xE5;
                    Value6 = (uint8_t)0x0F;
                }
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        p_LenOut = 2;
        p_TimeoutOut = 300;
        return BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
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

        /*case Srod::Device::CABLE_CAR_ATTR_SOFT_VERSION:
            {
                nLen = BuildCmd((uint8_t)0x82, (uint8_t)0x03, (uint8_t)0, (uint8_t)0x49, (uint8_t)0x5F, (uint8_t)0xAF, p_Cmd);
                return nLen;
            }*/
        case Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING:
            {
                uint8_t Value1 = (uint8_t)0x83;
                uint8_t Value2 = (uint8_t)0x03;
                int op = p_ProtocolCmd.cableCarAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    nLen = BuildCmd(Value1, Value2, (uint8_t)0x20, (uint8_t)0x0E, (uint8_t)0x5F, (uint8_t)0xAF, p_Cmd);
                    p_LenOut = 25;
                    p_TimeoutOut = 300;
                    return nLen;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[25] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x03;
                    pValue[3] = (uint8_t)0x0E;
                    SerializeCalibrationParam(p_ProtocolCmd.cableCarAttr.mutable_attribute()->mutable_meter_calibrating(), pValue, 20);
                    nLen = BuildCmd(pValue, 24, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        p_LenOut = 9;
        p_TimeoutOut = 100;
        return BuildCmd((uint8_t)0x82, (uint8_t)0x03, (uint8_t)0x20, (uint8_t)0x1F, (uint8_t)0x5F, (uint8_t)0xAF, p_Cmd);
    }
    return Srod::Error::SROD_ERR_INVALID_PARAM;
}

int AnalogProtocolParser::SerializeCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint8_t Value1 = (uint8_t)0x82;
        uint8_t Value2 = (uint8_t)0xA1;
        uint8_t Value3 = 0;
        uint8_t Value4 = 0;
        uint8_t Value5 = 0;
        uint8_t Value6 = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CAR_CTRL_ILFTER_STOP:
        case Srod::Device::CAR_CTRL_ILFTER_UP:
        case Srod::Device::CAR_CTRL_ILFTER_DOWN:
            {
                Value4 = (uint8_t)0x1C;
                if (p_ProtocolCmd.currentCmd == Srod::Device::CAR_CTRL_ILFTER_STOP)
                    break;
                else if (p_ProtocolCmd.currentCmd == Srod::Device::CAR_CTRL_ILFTER_UP)
                    Value6 = (uint8_t)0x01;
                else if (p_ProtocolCmd.currentCmd == Srod::Device::CAR_CTRL_ILFTER_DOWN)
                    Value6 = (uint8_t)0x02;
                break;
            }
        case Srod::Device::CAR_CTRL_CAMERA_SWITCH:
            {
                Value2 = (uint8_t)0x02;
                Value4 = (uint8_t)0x10;
                Value6 = (uint8_t)p_ProtocolCmd.carCtrl.params(0);
                break;
            }
        case Srod::Device::CAR_CTRL_MOVE_STOP:
            {
                Value4 = (uint8_t)0xD3;
                nLen = BuildCmd((uint8_t)0x82, (uint8_t)0xA1, (uint8_t)0, Value4, Value5, Value6, p_Cmd);
                Value4 = (uint8_t)0x14;
                nLen = BuildCmd((uint8_t)0x82, (uint8_t)0xA1, (uint8_t)0, Value4, Value5, Value6, p_Cmd);
                return nLen;
            }
        case Srod::Device::CAR_CTRL_MOVE_FORWARD:
        case Srod::Device::CAR_CTRL_MOVE_BACKWARD:
            {
                Value4 = (uint8_t)0xD3;
                Value5 = (uint8_t)(p_ProtocolCmd.carCtrl.params(0) * 14);
                Value6 = (uint8_t)0x1E;
                break;
            }
        case Srod::Device::CAR_CTRL_MOVE_LEFT:
        case Srod::Device::CAR_CTRL_MOVE_RIGHT:
            {
                int val = p_ProtocolCmd.carCtrl.params(0) * 2;
                if (val > 255)
                    val = 255;
                Value4 = (uint8_t)0x14;
                Value5 = (uint8_t)val;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::CAR_CTRL_SUB_LAMP:
            {
                Value2 = (uint8_t)0x02;
                Value4 = (uint8_t)0x06;
                Value6 = (uint8_t)(p_ProtocolCmd.carCtrl.params(0) * 10);
                p_LenOut = 0;      //模拟辅光灯模块无应答
                p_TimeoutOut = 300;
                nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
                return nLen;
            }
        case Srod::Device::CAR_CTRL_BACK_LAMP:
            {
                Value2 = (uint8_t)0x02;
                Value4 = (uint8_t)0x07;
                Value6 = (uint8_t)(p_ProtocolCmd.carCtrl.params(0) * 10);
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
        p_LenOut = 2;
        p_TimeoutOut = 300;
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        uint8_t Value1 = (uint8_t)0x83;
        uint8_t Value2 = (uint8_t)0x02;
        uint8_t Value3 = 0;
        uint8_t Value4 = 0;
        uint8_t Value5 = 0;
        uint8_t Value6 = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::CAR_ATTR_PRODUCT_ID:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x02;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 19;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t strID[19] = { 0 };
                    strID[0] = Value1;
                    strID[1] = Value2;
                    strID[2] = (uint8_t)0x02;
                    strID[3] = (uint8_t)0;
                    std::string carID = p_ProtocolCmd.carAttr.attribute().product_id();
                    int IDlen = carID.length();
                    if (IDlen > 14)
                        return -1;
                    carID.copy((char*)(strID + 4), IDlen, 0);
                    for (int i = 0; i < 14 - IDlen; i++)
                        strID[4 + i + IDlen] = (uint8_t)0;
                    nLen = BuildCmd(strID, 18, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        case Srod::Device::CAR_ATTR_SOFT_VERSION_LOW:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value1 = (uint8_t)0x82;
                    Value4 = (uint8_t)0x45;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 7;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    Value4 = (uint8_t)0x44;
                    std::string softVer = p_ProtocolCmd.carAttr.attribute().soft_version_low();
                    Value5 = (uint8_t)(softVer.c_str()[1]);
                    Value6 = (uint8_t)(softVer.c_str()[0]);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    break;
                }
            }
        case Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x20;
                    Value4 = (uint8_t)0x0E;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 21;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[21] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x03;
                    pValue[3] = (uint8_t)0x0E;
                    SerializeCalibrationParam(p_ProtocolCmd.carAttr.mutable_attribute()->mutable_cabin_pressure_calibrating(), pValue, 16);
                    nLen = BuildCmd(pValue, 20, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        case Srod::Device::CAR_ATTR_PITCH_CALIBRATING:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x20;
                    Value4 = (uint8_t)0x1E;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 21;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[21] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x03;
                    pValue[3] = (uint8_t)0x1E;
                    SerializeCalibrationParam(p_ProtocolCmd.carAttr.mutable_attribute()->mutable_pitch_calibrating(), pValue, 16);
                    nLen = BuildCmd(pValue, 20, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        case Srod::Device::CAR_ATTR_ROLL_CALIBRATING:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x20;
                    Value4 = (uint8_t)0x2E;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 21;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[21] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x03;
                    pValue[3] = (uint8_t)0x2E;
                    SerializeCalibrationParam(p_ProtocolCmd.carAttr.mutable_attribute()->mutable_roll_calibrating(), pValue, 16);
                    nLen = BuildCmd(pValue, 20, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        case Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING:
            {
                int op = p_ProtocolCmd.carAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x20;
                    Value4 = (uint8_t)0x5E;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 21;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[21] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x03;
                    pValue[3] = (uint8_t)0x5E;
                    SerializeCalibrationParam(p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_height_calibrating(), pValue, 16);
                    nLen = BuildCmd(pValue, 20, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        //升降架气压只有查询命令
        /*case Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING:
        {
        	Value1 = (uint8_t)0x83;
        	Value2 = (uint8_t)0x01;
        	int op = p_ProtocolCmd.carAttr.op();
        	if (op == Srod::Device::OPERATION_TYPE::OP_GET)
        	{
        		uint8_t Value4 = (uint8_t)0x59;
        		uint8_t Value5 = (uint8_t)0x5F;
        		uint8_t Value6 = (uint8_t)0xAF;
        		break;
        	}
        	else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
        	{
        		uint8_t pValue[24] = { 0 };
        		pValue[0] = Value1;
        		pValue[1] = Value2;
        		pValue[2] = (uint8_t)0x03;
        		pValue[3] = (uint8_t)0x5E;
        		SerializeCalibrationParam(p_ProtocolCmd.carAttr.mutable_attribute()->mutable_lifter_height_calibrating, pValue);
        		nLen = BuildCmd(pValue, 24, p_Cmd);
        		return nLen;
        	}
        }*/
        //case Srod::Device::CAR_ATTR_PITCH_CALIBRATING: //小车温度
        //case Srod::Device::CAR_ATTR_PITCH_CALIBRATING: //小车电压
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        p_LenOut = 17;
        p_TimeoutOut = 100;
        nLen = BuildCmd((uint8_t)0x82, (uint8_t)0x02, (uint8_t)0x01, (uint8_t)0x0F, (uint8_t)0x5F, (uint8_t)0xAF, p_Cmd);
    }
    return nLen;
}

int AnalogProtocolParser::SerializePtz(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut)
{
    int nLen = 0;
    if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_CTRL)
    {
        uint8_t Value1 = (uint8_t)0x82;
        uint8_t Value2 = (uint8_t)0x01;
        uint8_t Value3 = 0;
        uint8_t Value4 = 0;
        uint8_t Value5 = 0;
        uint8_t Value6 = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::PTZ_CTRL_STOP:
            {
                if (p_ProtocolCmd.ptzCtrl.params(0) == 1)
                    Value4 = (uint8_t)0x03;
                else if (p_ProtocolCmd.ptzCtrl.params(0) == 2)
                    Value4 = (uint8_t)0x04;
                break;
            }
        case Srod::Device::PTZ_CTRL_LEFT:
            {
                Value4 = (uint8_t)0x03;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_RIGHT:
            {
                Value4 = (uint8_t)0x03;
                Value6 = (uint8_t)0x02;
                break;
            }
        case Srod::Device::PTZ_CTRL_UP:
            {
                Value4 = (uint8_t)0x04;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_DOWN:
            {
                Value4 = (uint8_t)0x04;
                Value6 = (uint8_t)0x02;
                break;
            }
        case Srod::Device::PTZ_CTRL_ROTATE360:
            {
                Value4 = (uint8_t)0x54;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_CENTER:
            {
                Value4 = (uint8_t)0x50;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_VANGLE:
            {
                Value4 = (uint8_t)0x5B;
                short angle = p_ProtocolCmd.ptzCtrl.params(1);
                Value5 = (uint8_t)(angle >> 8);
                Value6 = (uint8_t)(angle & 0xFF);
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_HANGLE:
            {
                Value4 = (uint8_t)0x5A;
                short angle = p_ProtocolCmd.ptzCtrl.params(0);
                Value5 = (uint8_t)(angle >> 8);
                Value6 = (uint8_t)(angle & 0xFF);
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_VSPEED:
            {
                Value4 = (uint8_t)0x56;
                Value6 = (uint8_t)p_ProtocolCmd.ptzCtrl.params(0);
                break;
            }
        case Srod::Device::PTZ_CTRL_SET_HSPEED:
            {
                Value4 = (uint8_t)0x55;
                Value6 = (uint8_t)p_ProtocolCmd.ptzCtrl.params(0);
                break;
            }
        case Srod::Device::PTZ_CTRL_RESET:
            {
                Value4 = (uint8_t)0x66;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_ZOOM_STOP:
            {
                Value4 = (uint8_t)0x08;
                break;
            }
        case Srod::Device::PTZ_CTRL_ZOOM_IN:
            {
                Value4 = (uint8_t)0x08;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_ZOOM_OUT:
            {
                Value4 = (uint8_t)0x08;
                Value6 = (uint8_t)0x02;
                break;
            }
        case Srod::Device::PTZ_CTRL_FOUCS_STOP:
            break;
        case Srod::Device::PTZ_CTRL_FOUCS_AUTO:
            {
                Value1 = (uint8_t)0x81;
                Value3 = (uint8_t)0x04;
                Value4 = (uint8_t)0x38;
                Value5 = (uint8_t)0x02;
                Value6 = (uint8_t)0xFF;
                break;
            }
        case Srod::Device::PTZ_CTRL_FOUCS_MANUAL:
            {
                Value1 = (uint8_t)0x81;
                Value3 = (uint8_t)0x04;
                Value4 = (uint8_t)0x38;
                Value5 = (uint8_t)0x03;
                Value6 = (uint8_t)0xFF;
                break;
            }
        case Srod::Device::PTZ_CTRL_FOUCS_FAR:
            {
                Value1 = (uint8_t)0x81;
                Value3 = (uint8_t)0x04;
                Value4 = (uint8_t)0x08;
                Value5 = (uint8_t)0x02;
                Value6 = (uint8_t)0xFF;
                break;
            }
        case Srod::Device::PTZ_CTRL_FOUCS_NEAR:
            {
                Value1 = (uint8_t)0x81;
                Value3 = (uint8_t)0x04;
                Value4 = (uint8_t)0x08;
                Value5 = (uint8_t)0x03;
                Value6 = (uint8_t)0xFF;
                break;
            }
        case Srod::Device::PTZ_CTRL_MAIN_LAMP:
            {
                Value4 = (uint8_t)0x05;
                Value6 = (uint8_t)(p_ProtocolCmd.ptzCtrl.params(0) * 10);
                break;
            }
        case Srod::Device::PTZ_CTRL_SUB_LAMP:
            {
                Value4 = (uint8_t)0x4D;
                Value6 = (uint8_t)(p_ProtocolCmd.ptzCtrl.params(0) * 10);
                p_LenOut = 0;      //模拟辅光灯模块无应答
                p_TimeoutOut = 300;
                nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
                return nLen;
            }
        case Srod::Device::PTZ_CTRL_DEMIST_ON:
            {
                Value4 = (uint8_t)0x4E;
                Value6 = (uint8_t)0x01;
                break;
            }
        case Srod::Device::PTZ_CTRL_DEMIST_OFF:
            {
                Value4 = (uint8_t)0x4E;
                Value6 = (uint8_t)0x00;
                break;
            }
        case Srod::Device::PTZ_CTRL_LASER_ON:
        case Srod::Device::PTZ_CTRL_LASER_OFF:
            {
                Value4 = (uint8_t)0x4F;
                Value6 = (uint8_t)p_ProtocolCmd.ptzCtrl.params(0);
                break;
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        p_LenOut = 2;
        p_TimeoutOut = 300;
        nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
    }
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        uint8_t Value1 = (uint8_t)0x83;
        uint8_t Value2 = (uint8_t)0x01;
        uint8_t Value3 = 0;
        uint8_t Value4 = 0;
        uint8_t Value5 = 0;
        uint8_t Value6 = 0;
        switch (p_ProtocolCmd.currentCmd)
        {
        case Srod::Device::PTZ_ATTR_PRODUCT_ID:
            {
                int op = p_ProtocolCmd.ptzAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x10;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 19;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t strID[19] = { 0 };
                    strID[0] = Value1;
                    strID[1] = Value2;
                    strID[2] = (uint8_t)0x02;
                    strID[3] = (uint8_t)0;
                    std::string ptzID = p_ProtocolCmd.ptzAttr.attribute().product_id();
                    int IDlen = ptzID.length();
                    if (IDlen > 14)
                        return -1;
                    ptzID.copy((char*)(strID + 4), IDlen, 0);
                    for (int i = 0; i < 14 - IDlen; i++)
                        strID[4 + i + IDlen] = (uint8_t)0;
                    nLen = BuildCmd(strID, 18, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        case Srod::Device::PTZ_ATTR_SOFT_VERSION:
            {
                Value1 = (uint8_t)0x82;
                int op = p_ProtocolCmd.ptzAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {

                    Value4 = (uint8_t)0x41;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 7;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    Value4 = (uint8_t)0x40;
                    std::string softVer = p_ProtocolCmd.ptzAttr.attribute().soft_version();
                    Value5 = (uint8_t)(softVer.c_str()[1]);
                    Value6 = (uint8_t)(softVer.c_str()[0]);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    break;
                }
            }
        case Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING:
            {
                int op = p_ProtocolCmd.ptzAttr.op();
                if (op == Srod::Device::OPERATION_TYPE::OP_GET)
                {
                    Value3 = (uint8_t)0x21;
                    Value4 = (uint8_t)0x0E;
                    Value5 = (uint8_t)0x5F;
                    Value6 = (uint8_t)0xAF;
                    p_LenOut = 21;
                    p_TimeoutOut = 300;
                    break;
                }
                else if (op == Srod::Device::OPERATION_TYPE::OP_SET)
                {
                    uint8_t pValue[21] = { 0 };
                    pValue[0] = Value1;
                    pValue[1] = Value2;
                    pValue[2] = (uint8_t)0x05;
                    pValue[3] = (uint8_t)0x0E;
                    SerializeCalibrationParam(p_ProtocolCmd.ptzAttr.mutable_attribute()->mutable_pressure_calibrating(), pValue, 16);
                    nLen = BuildCmd(pValue, 20, p_Cmd);
                    p_LenOut = 2;
                    p_TimeoutOut = 300;
                    return nLen;
                }
            }
        default:
            return Srod::Error::SROD_ERR_INVALID_PARAM;
        }
        nLen = BuildCmd(Value1, Value2, Value3, Value4, Value5, Value6, p_Cmd);
    }
    //1090F机头轮询命令
    else if (p_ProtocolCmd.cmdType == CmdType::DEVICE_CMD_STATUS)
    {
        p_LenOut = 17;
        p_TimeoutOut = 100;
        nLen = BuildCmd((uint8_t)0x84, (uint8_t)0x01, (uint8_t)0, (uint8_t)0x6A, (uint8_t)0, (uint8_t)0, p_Cmd);
    }
    return nLen;
}

int AnalogProtocolParser::BuildCmd(uint8_t p_Value1, uint8_t p_Value2, uint8_t p_Value3, uint8_t p_Value4, uint8_t p_Value5, uint8_t p_Value6, uint8_t* p_Cmd)
{
    p_Cmd[0] = p_Value1;
    p_Cmd[1] = p_Value2;
    p_Cmd[2] = p_Value3;
    p_Cmd[3] = p_Value4;
    p_Cmd[4] = p_Value5;
    p_Cmd[5] = p_Value6;
    p_Cmd[6] = CalcCRC8(p_Cmd, 6);
    return 7;
}

int AnalogProtocolParser::BuildCmd(uint8_t* p_Value, int p_Len, uint8_t* p_Cmd)
{
    uint8_t crc = CalcCRC8(p_Value, p_Len);
    memcpy(p_Cmd, p_Value, p_Len);
    p_Cmd[p_Len] = crc;
    return p_Len + 1;
}

int AnalogProtocolParser::PraseCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd)
{
    if (p_CalibData == nullptr || p_Cmd == nullptr)
        return Srod::Error::SROD_ERR_SUCCESS;
    p_CalibData->set_measure_high((short)((p_Cmd[4] << 8) + p_Cmd[5]));
    p_CalibData->set_calibrating_high((short)((p_Cmd[6] << 8) + p_Cmd[7]));
    p_CalibData->set_alarm_high((short)((p_Cmd[8] << 8) + p_Cmd[9]));
    p_CalibData->set_limit_high((short)((p_Cmd[10] << 8) + p_Cmd[11]));
    p_CalibData->set_measure_low((short)((p_Cmd[12] << 8) + p_Cmd[13]));
    p_CalibData->set_calibrating_low((short)((p_Cmd[14] << 8) + p_Cmd[15]));
    p_CalibData->set_alarm_low((short)((p_Cmd[16] << 8) + p_Cmd[17]));
    p_CalibData->set_limit_low((short)((p_Cmd[18] << 8) + p_Cmd[19]));
    return Srod::Error::SROD_ERR_SUCCESS;
}

int AnalogProtocolParser::PraseMeterCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd)
{
    if (p_CalibData == nullptr || p_Cmd == nullptr)
        return Srod::Error::SROD_ERR_SUCCESS;
    p_CalibData->set_measure_high((int)((p_Cmd[4] << 24) + (p_Cmd[5] << 16) + (p_Cmd[6] << 8) + p_Cmd[7]));
    p_CalibData->set_calibrating_high((short)((p_Cmd[8] << 8) + p_Cmd[9]));
    p_CalibData->set_alarm_high((short)((p_Cmd[10] << 8) + p_Cmd[11]));
    p_CalibData->set_limit_high((short)((p_Cmd[12] << 8) + p_Cmd[13]));

    p_CalibData->set_measure_low((int)((p_Cmd[14] << 24) + (p_Cmd[15] << 16) + (p_Cmd[16] << 8) + p_Cmd[17]));
    p_CalibData->set_calibrating_low((short)((p_Cmd[18] << 8) + p_Cmd[19]));
    p_CalibData->set_alarm_low((short)((p_Cmd[20] << 8) + p_Cmd[21]));
    p_CalibData->set_limit_low((short)((p_Cmd[22] << 8) + p_Cmd[23]));
    return Srod::Error::SROD_ERR_SUCCESS;
}

int AnalogProtocolParser::SerializeCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd, int p_len)
{
    if (p_len == 20)
    {
        int measureH = p_CalibData->measure_high();
        p_Cmd[4] = (measureH >> 24) & 0xFF;
        p_Cmd[5] = (measureH >> 16) & 0xFF;
        p_Cmd[6] = (measureH >> 8) & 0xFF;
        p_Cmd[7] = measureH & 0xFF;
        short calibratingH = p_CalibData->calibrating_high();
        p_Cmd[8] = (calibratingH >> 8) & 0xFF;
        p_Cmd[9] = calibratingH & 0xFF;
        short alarmH = p_CalibData->alarm_high();
        p_Cmd[10] = (alarmH >> 8) & 0xFF;
        p_Cmd[11] = alarmH & 0xFF;
        short limitH = p_CalibData->limit_high();
        p_Cmd[12] = (limitH >> 8) & 0xFF;
        p_Cmd[13] = limitH & 0xFF;
        int measureL = p_CalibData->measure_low();
        p_Cmd[14] = (measureL >> 24) & 0xFF;
        p_Cmd[15] = (measureL >> 16) & 0xFF;
        p_Cmd[16] = (measureL >> 8) & 0xFF;
        p_Cmd[17] = measureL & 0xFF;
        short calibratingL = p_CalibData->calibrating_low();
        p_Cmd[18] = (calibratingL >> 8) & 0xFF;
        p_Cmd[19] = calibratingL & 0xFF;
        short alarmL = p_CalibData->alarm_low();
        p_Cmd[20] = (alarmL >> 8) & 0xFF;
        p_Cmd[21] = alarmL & 0xFF;
        short limitL = p_CalibData->limit_low();
        p_Cmd[22] = (limitL >> 8) & 0xFF;
        p_Cmd[23] = limitL & 0xFF;
    }
    else if (p_len == 16)
    {
        int measureH = p_CalibData->measure_high();
        p_Cmd[4] = (measureH >> 8) & 0xFF;
        p_Cmd[5] = measureH & 0xFF;
        int calibratingH = p_CalibData->calibrating_high();
        p_Cmd[6] = (calibratingH >> 8) & 0xFF;
        p_Cmd[7] = calibratingH & 0xFF;
        int alarmH = p_CalibData->alarm_high();
        p_Cmd[8] = (alarmH >> 8) & 0xFF;
        p_Cmd[9] = alarmH & 0xFF;
        int limitH = p_CalibData->limit_high();
        p_Cmd[10] = (limitH >> 8) & 0xFF;
        p_Cmd[11] = limitH & 0xFF;
        int measureL = p_CalibData->measure_low();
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
    return 0;
}
