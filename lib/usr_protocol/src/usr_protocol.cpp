#include "usr_protocol.h"
#include <memory.h>
#include "USRError.h"
#include "UsrCommonConst.h"
#include "command/TsUnsCommand.h"

int USR_PackageCmd(void* cmd, int cmdSize, char* cmdBuff, int* cmdLen)
{
    if (NULL == cmdBuff)
        return USR_ERR_SYS_NULL_POINTER;

    memcpy(cmdBuff, cmd, cmdSize);
    *cmdLen = cmdSize;
    return 0;
}

int USR_PackageRobotSimpleCmd(uint cmdID, uint seq, const char* robotID, char* cmdBuff, int* cmdLen)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(cmdID, seq, robotID);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageCtrlRobotMotion(uint seq, const char* robotID, short speed, char* cmdBuff, int* cmdLen)
{
    TsCtrlRobotMotionCmd reqCmd(seq);
    reqCmd.SetCmdParam(robotID, speed);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageSetRobotLamp(uint seq, const char* robotID, ushort lampID, unsigned char lamp, char* cmdBuff, int* cmdLen)
{
    TsSetRobotLampCmd reqCmd(seq);
    reqCmd.SetCmdParam(robotID, lampID, lamp);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageSetRobotAvoidObstacle(uint seq, const char* robotID, ushort avoidObstacle, char* cmdBuff, int* cmdLen)
{
    TsSetRobotAvoidObstacleCmd reqCmd(seq);
    reqCmd.SetCmdParam(robotID, avoidObstacle);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageRobotParking(uint seq, const char* robotID, unsigned char parking, char* cmdBuff, int* cmdLen)
{
    TsRobotParkingCmd reqCmd(seq);
    reqCmd.SetCmdParam(robotID, parking);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageRobotScram(uint seq, const char* robotID, char* cmdBuff, int* cmdLen)
{
    return USR_PackageRobotSimpleCmd(CST_CMD_ROBOT_SCRAM, seq, robotID, cmdBuff, cmdLen);
}

int USR_PackageRobotClear(uint seq, const char* robotID, char* cmdBuff, int* cmdLen)
{
    return USR_PackageRobotSimpleCmd(CST_CMD_ROBOT_CLEAR, seq, robotID, cmdBuff, cmdLen);
}

int USR_PackageRobotCharge(uint seq, const char* robotID, uchar chargeOperation, char* cmdBuff, int* cmdLen)
{
    TsRobotChargeCmd reqCmd(seq);
    strcpy(reqCmd.tsChargeCtrl.sRobotID, robotID);
    reqCmd.tsChargeCtrl.cOperation = chargeOperation;
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageRobotReviseLocation(uint seq, const char* robotID, int location, char* cmdBuff, int* cmdLen)
{
    TsRobotLocationCmd reqCmd(CST_CMD_ROBOT_REVISE_LOCATION, seq);
    reqCmd.SetCmdParam(robotID, location);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageRobotPtzCtrl(uint seq, const char* robotID, ushort ptzID, ushort ctrlType, uint ctrlParam, char* cmdBuff, int* cmdLen)
{
    TsRobotPtzCtrlCmd reqCmd(seq);
    TsRobotPtzCtrl* ptzCtrl = &reqCmd.tsPtzCtrl;
    strcpy(ptzCtrl->sRobotID, robotID);
    ptzCtrl->nPtzID = ptzID;
    ptzCtrl->nCtrlType = ctrlType;
    ptzCtrl->nCtrlParam = ctrlParam;
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}

int USR_PackageRobotRestart(uint seq, const char* robotID, char* cmdBuff, int* cmdLen)
{
    return USR_PackageRobotSimpleCmd(CST_CMD_ROBOT_RESTART, seq, robotID, cmdBuff, cmdLen);
}

int USR_PackageRobotBackhome(uint seq, const char* robotID, char* cmdBuff, int* cmdLen)
{
    return USR_PackageRobotSimpleCmd(CST_CMD_ROBOT_BACK_HOME, seq, robotID, cmdBuff, cmdLen);
}

int USR_PackageRobotGotoLocation(uint seq, const char* robotID, int location, char* cmdBuff, int* cmdLen)
{
    TsRobotLocationCmd reqCmd(CST_CMD_ROBOT_GOTO_LOCATION, seq);
    reqCmd.SetCmdParam(robotID, location);
    return USR_PackageCmd(&reqCmd, sizeof(reqCmd), cmdBuff, cmdLen);
}
