#ifndef _UNS_TOURREPORTPDF_H
#define _UNS_TOURREPORTPDF_H
#include "thread/TcUnsThread.h"
#include <string>
#include "usr_report.h"



class  UnsTourReportPdf : public TcUnsThread
{
public:
    static UnsTourReportPdf* GetInstance();
    virtual ~UnsTourReportPdf();

    void SetFilePath(const char* tarPath, const char* pdfPath);
    void SetCallbackHandleStatus(funcCallbackReportHandleStatus cbFunc, unsigned int dwUser);

    void CallbackSendStatus(int status);
    int HtmlToPdf(const char* xmlPath, const char* pdfPath);
    int TarGzToXml(const char* tarGzPath);
    int ExtractFiles();
    void DelTempFile();
private:
    UnsTourReportPdf();

    virtual int Thread();

private:
    std::string                         m_szTarGzPath;
    std::string                         m_szPdfPath;
    std::string                         m_strXmlFileName;           // xml的文件名称
    std::string                         m_strXmlPath;              //xml的路径
    std::string                         m_strTarGzFilePath;         //.tar.gz所在的文件夹路径
    std::string                         m_strXmlFilePath;           //xml所在的文夹路径
    funcCallbackReportHandleStatus      m_cbFunc;
    unsigned long                       m_nReportStatus;
    unsigned int                        m_ndwUser;
};


#endif   // _UNS_TOURREPORTPDF_H