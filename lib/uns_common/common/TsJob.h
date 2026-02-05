#ifndef _TS_JOB_H_
#define _TS_JOB_H_


enum TeJobStatus
{
    ENM_JOB_IDLE = 0,		//空闲
    ENM_JOB_ADD,			//添加
    ENM_JOB_WORKING,		//开始处理
    ENM_JOB_WAIT_RESULT,	//等待处理结果
    ENM_JOB_FINISH			//处理完成
};

typedef struct TsJob
{
    TeJobStatus				teJobStatus;	//任务状态
    unsigned int			nJobType;	//任务类型，等同于CommandID
    void*					pInParam;	//输入参数
    unsigned short			nInParamLen;
    void*					pOutParam;	//输出参数
    unsigned short			nOutParamSize;
    int						nRet;		//任务返回值
} TsJob;

#endif //_TS_JOB_H_