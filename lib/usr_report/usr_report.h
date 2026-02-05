#ifndef USR_REPORT_H
#define USR_REPORT_H

#ifndef USR_C_API
#define USR_C_API  extern "C" __declspec(dllexport)
#endif

//巡检报告解压及解析过程
enum TeTourReportAnalysisStatus
{
    ENM_TOUR_REPORT_IDLE = 0,
    ENM_TOUR_REPORT_DECOMPRESSING_START,                  //开始解压文件
    ENM_TOUR_REPORT_DECOMPRESSING_END,                    //解压完成
    ENM_TOUR_REPORT_ANALYSIS_START,                       //开始解析文件
    ENM_TOUR_REPORT_ANALYSIS_END,                         //解析完成
    ENM_TOUR_REPORT_DECOMPRESSING_FAILED,                 //解压文件失败
    ENM_TOUR_REPORT_ANALYSIS_FAILED                       //解析失败
};

/*
status 为TeTourReportAnalysisStatus的枚举值
*/
//dwUser 为当解压及解析巡检报告状态 
typedef int(__stdcall* funcCallbackReportHandleStatus)(int status, unsigned int dwUser);

/*
* @brief 将html转成pdf输出
* @param  tarPath  [in]  为巡检报告中的.tar.gz的路径
* @param  pdfPath  [out]  为pdf的输出路径
*/
USR_C_API int USR_HtmlToPdf(const char* tarGzPath, const char* pdfPath, funcCallbackReportHandleStatus func, unsigned int dwUser);

/*
* @brief 将html转成pdf输出
* @param  tarPath  [in]  为巡检报告中的.tar.gz的路径
//* @param  xmlPath  [out]  为xml的输出路径
*/
USR_C_API int USR_TarGzToXml(const char* tarGzPath);

#endif // USR_REPORT_H
