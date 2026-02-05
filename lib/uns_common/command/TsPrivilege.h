// #ifndef _TS_PRIVILEGE_H_
// #define _TS_PRIVILEGE_H_
//
// //#include "UsrCommonConst.h"
// #include "TsUnsDomain.h"
//
//
// /**********************************************************************/
// //此处用于控制文件编译字节对齐，拷贝时两行注释间内容需一起拷贝，
// //结束处的“恢复默认对齐状态”部分也要一起拷贝，否则win32下pragma pack入栈出栈不匹配
// #ifdef WIN32
// #pragma pack(push, 1)
// #endif
//
// #ifndef WIN32
// #ifndef _PACKED_1_
// #define _PACKED_1_ __attribute__((packed, aligned(1)))	// for gcc
// #endif
// #else
// #ifndef _PACKED_1_
// #define _PACKED_1_
// #endif
// #endif
// /**********************************************************************/
//
//
// /************************************************************************
// 权限值参见 UsrPrivilegeConst.h
// ************************************************************************/
// typedef struct TsRobotPrivilege
// {
// 	char	sRobotID[ROBOT_ID_LEN];
// 	INT64	nPrivilege;
// }_PACKED_1_ TsRobotPrivilege;
//
// enum TeDvsPrivilegeType
// {
// 	ENM_DVS_PRIVILEGE_ALL = 0,		//所有设备
// 	ENM_DVS_PRIVILEGE_SPECIFIED		//指定设备
// };
//
// typedef struct TsPrivilege
// {
// 	INT64				nSystemPrivilege;
//
// 	TeDvsPrivilegeType	teDvsPrivilegeType;
// 	INT64				nDvsPrivilege;
// 	TsRobotPrivilege	arrRobotPrivilege[MAX_ROBOT_NUM];
//
// 	//int					nRoadBasePrivilege;
// }_PACKED_1_ TsPrivilege;
//
// typedef struct TsUser
// {
// 	char		sName[MAX_USER_LEN];
// 	char		sPwd[MAX_PWD_LEN];
// 	char		sGroupName[MAX_GROUP_LEN];
// 	bool		bMultiLogin;
// }_PACKED_1_ TsUser;
//
// typedef struct TsGroup
// {
// 	char			sGroupName[MAX_GROUP_LEN];
// 	TsPrivilege		tsPrivilege;
// }_PACKED_1_ TsGroup;
//
// /**********************************************************************/
// //恢复默认对齐状态
// #ifdef WIN32
// #pragma pack(pop)
// #endif
// /**********************************************************************/
//
// #endif //_TS_PRIVILEGE_H_
