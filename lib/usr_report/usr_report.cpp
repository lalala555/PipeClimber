#include "usr_report.h"
#include "UnsTourReportPdf.h"
#include "common/UnsOutputDebug.h"
#include "include/USRError.h"

int USR_HtmlToPdf(const char* tarGzPath, const char* pdfPath, funcCallbackReportHandleStatus func, unsigned int dwUser)
{
    if (NULL == tarGzPath || NULL == pdfPath)
    {
        //   unsOutputDebug("%s %d ret:%d\n", __FUNCTION__, __LINE__, USR_ERR_SYS_NULL_POINTER);
        return USR_ERR_SYS_NULL_POINTER;
    }

    UnsTourReportPdf* pTourReport = UnsTourReportPdf::GetInstance();
    if (pTourReport->IsRunning())
    {
        //unsOutputDebug("%s %d ret:%d\n", __FUNCTION__, __LINE__, USR_ERR_SYS_NULL_POINTER);
        pTourReport->Stop();
    }

    pTourReport->SetFilePath(tarGzPath, pdfPath);
    pTourReport->SetCallbackHandleStatus(func, dwUser);
    if (pTourReport->Start())
        return USR_SUCCESS;

    return USR_ERR_THREAD_START_FAILED;
}

int USR_TarGzToXml(const char* tarGzPath)
{
    UnsTourReportPdf* pTourReport = UnsTourReportPdf::GetInstance();
    return pTourReport->TarGzToXml(tarGzPath);
}