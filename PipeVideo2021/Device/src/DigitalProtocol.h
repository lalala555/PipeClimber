#pragma once
#include <cstdint>

namespace DigitalProtocolDef
{
#define NET_PACK_HEAD_BYTES                 2       //包头占几个字节
#define NET_PACK_MASTER_BYTES               1       //包主设备协议类型占几个字节
#define NET_PACK_SLAVE_BYTES                1       //包从设备编号占几个字节
#define NET_PACK_CODE_BYTES                 1       //包命令编码占几个字节
#define NET_PACK_LENGTH_BYTES               1       //包长度占几个字节
#define NET_PACK_CRC_BYTES                  2       //包CRC占几个字节
#define NET_PACK_TAIL_BYTES                 1       //包尾占几个字节
#define NET_PACK_FRAME_BYTES                (NET_PACK_HEAD_BYTES + \
        NET_PACK_MASTER_BYTES + \
        NET_PACK_SLAVE_BYTES + \
        NET_PACK_CODE_BYTES  + \
        NET_PACK_LENGTH_BYTES + \
        NET_PACK_CRC_BYTES   + \
        NET_PACK_TAIL_BYTES)       //包框架占几个字节
#define NET_PACK_FUNTION_CODE_BYTES          2                          //命名功能码占几个字节

#define NET_PACK_HEAD_H                      (0xAA)
#define NET_PACK_HEAD_L                      (0xAA)
#define NET_PACK_TAIL                        (0xAA)
#define NET_PACK_DATA_MAX_SIZE               247

    /**
    * @brief  主设备协议类型
    */
#define NET_PACK_MASTER_PC                   0xF1        //主设备协议类型,主控器
#define NET_PACK_MASTER_ACCESSORIES          0xF2        //主设备协议类型,特定设备与附属器件间
#define NET_PACK_MASTER_HANDSET              0xF3        //主设备协议类型,遥控器
#define NET_PACK_MASTER_TABLET_PC            0xF4        //主设备协议类型,平板模式
#define NET_PACK_MASTER_REMOTE_CTRL_CENTER   0xF5        //主设备协议类型,中心模式（远程控制）
#define NET_PACK_MASTER_PASS_THROUGH         0xFA        //主设备协议类型,透传协议模式


    /**
    * @brief  从设备编号
    */
#define NET_PACK_SLAVE_CABLE                 0x01        //从设备编号，线车编号
#define NET_PACK_SLAVE_CAR                   0x02        //从设备编号，车体编号
#define NET_PACK_SLAVE_PTZ                   0x03        //从设备编号，机头编号
#define NET_PACK_SLAVE_LIFT                  0x04        //从设备编号，升降架编号
#define NET_PACK_SLAVE_LIGHT                 0x05        //从设备编号，辅光
#define NET_PACK_SLAVE_HANDSET               0x06        //从设备编号，遥控器
#define NET_PACK_SLAVE_JOYSTICK              0x07        //从设备编号，手柄
#define NET_PACK_SLAVE_BROADCAST             0xFF        //从设备编号，主设备进行广播的编号


    /**
    * @brief  命令编码
    */
#define NET_PACK_CODE_ONLINE_REQ             0x00        //命令编码,从设备在线查询，主到从，此时应不含任何数据单元，用来判定在线否。三次轮询，REQUEST
#define NET_PACK_CODE_ONLINE_RESP            0x40        //命令编码,从设备在线应答，从到主，此时应不含任何数据单元用来判定在线否。RESPONSE
#define NET_PACK_CODE_GET_REQ                0x01        //命令编码,查询，主到从,此时应含至少一个数据单元
#define NET_PACK_CODE_GET_RESP               0x41        //命令编码,查询的应答，从到主,此时应含至少一个数据单元
#define NET_PACK_CODE_SET_REQ                0x02        //命令编码,设置，主到从,此时应含至少一个数据单元
#define NET_PACK_CODE_SET_RESP               0x42        //命令编码,设置的应答，从到主,此时应含至少一个数据单元
#define NET_PACK_CODE_PASS_THROUGH           0x03        //命令编码,协议的承载，主到从,此时只含承载的协议包
#define NET_PACK_CODE_PASS_THROUGH_RESP      0x43        //命令编码,协议的承载，从到主,此时只含承载的协议包
}

class DigitalProtocol
{
public:
    static uint16_t crc16CcittFalse(const uint8_t* p_data, uint32_t size)
    {
        uint16_t crc = 0xFFFF; //CRC校验时初值
        for (uint32_t i = 0; i < size; i++)
        {
            crc = (uint8_t)(crc >> 8) | (crc << 8);
            crc ^= p_data[i];
            crc ^= (uint8_t)(crc & 0xFF) >> 4;
            crc ^= (crc << 8) << 4;
            crc ^= ((crc & 0xFF) << 4) << 1;
        }
        return crc;
    }

    static int EscapeSendCmd(uint8_t* p_tempCmd, int p_Len)
    {
        int nReplaceTimes = 0;
        for (int i = 0; i < p_Len; i++)
        {
            if (p_tempCmd[i] == (uint8_t)0x6E)
            {
                for (int j = p_Len - 1; j > i; j--)
                    p_tempCmd[j + 1] = p_tempCmd[j];
                p_tempCmd[i + 1] = (uint8_t)0x5D;
                nReplaceTimes++;
                continue;
            }

            if (p_tempCmd[i] == (uint8_t)0xAA)
            {
                p_tempCmd[i] = (uint8_t)0x6E;
                for (int j = p_Len - 1; j > i; j--)
                    p_tempCmd[j + 1] = p_tempCmd[j];
                p_tempCmd[i + 1] = (uint8_t)0x7D;
                nReplaceTimes++;
            }
        }
        return nReplaceTimes + p_Len;
    }

    static int EscapeRecvCmd(uint8_t* p_tempCmd, int p_Len)
    {
        int nReplaceTimes = 0;
        for (int i = 0; i < p_Len - 1; i++)
        {
            if (p_tempCmd[i] == (uint8_t)0x6E && p_tempCmd[i + 1] == (uint8_t)0x7D)
            {
                p_tempCmd[i] = (uint8_t)0xAA;
                for (int j = i + 1; j < p_Len - 1; j++)
                    p_tempCmd[j] = p_tempCmd[j + 1];

                nReplaceTimes++;
                continue;
            }

            if (p_tempCmd[i] == (uint8_t)0x6E && p_tempCmd[i + 1] == (uint8_t)0x5D)
            {
                p_tempCmd[i] = (uint8_t)0x6E;
                for (int j = i + 1; j < p_Len - 1; j++)
                    p_tempCmd[j] = p_tempCmd[j + 1];
                nReplaceTimes++;
            }
        }
        return p_Len - nReplaceTimes;
    }
};
