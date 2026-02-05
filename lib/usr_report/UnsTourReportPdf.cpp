#include "UnsTourReportPdf.h"
#include <QtPrintSupport/QPrinter>
#include <QTextDocument>
#include <QTextBlock>
#include <QFile>
#include <qDebug>
#include "xml/UsrTourReportXml.h"
#include "xml/UsrTourReportHtml.h"
#include "include/USRError.h"
#include <QFileInfo>
#include <QtWidgets/QApplication>
#include "common/UnsOutputDebug.h"
#include <QTextCodec>
#include "time/TcUnsTime.h"
#include <Qthread>
#include "common/TcDirTool.h"

wchar_t* ConvertW(const char* str, wchar_t* pUnicode, int size)
{
    int unicodeLen = MultiByteToWideChar(CP_ACP, 0, str, -1, NULL, 0) + 1;
    if (size < unicodeLen)
        return NULL;

    MultiByteToWideChar(CP_ACP, CP_ACP, str, -1, (LPWSTR)pUnicode, unicodeLen);

    return pUnicode;
}

int  UnsWinSystem(const char* exepath, char* cmd)
{
#if 1
    wchar_t wszFile[512];
    wchar_t wszPaameters[1024];
    ConvertW(exepath, wszFile, 512);
    ConvertW(cmd, wszPaameters, 1024);

    SHELLEXECUTEINFO ShExecInfo = { 0 };
    ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
    ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
    ShExecInfo.hwnd = NULL;
    ShExecInfo.lpVerb = L"open";
    ShExecInfo.lpFile = wszFile;//调用的程序名
    ShExecInfo.lpParameters = wszPaameters;//调用程序的命令行参数
    ShExecInfo.lpDirectory = NULL;
    ShExecInfo.nShow = SW_HIDE;//窗口状态为隐藏
    ShExecInfo.hInstApp = NULL;
    ShellExecuteEx(&ShExecInfo);
    WaitForSingleObject(ShExecInfo.hProcess, INFINITE);////等到该进程结束

    DWORD dwExitCode;
    GetExitCodeProcess(ShExecInfo.hProcess, &dwExitCode);

    if (0 == dwExitCode)                 //进程退出错误码 0是成功
        return USR_SUCCESS;

    return USR_ERR_SYS_HANDLE_FAILED;    //系统处理错误
#endif
}

UnsTourReportPdf* UnsTourReportPdf::GetInstance()
{
    static UnsTourReportPdf obj;
    return &obj;
}

UnsTourReportPdf::UnsTourReportPdf()
    : TcUnsThread("usr_report"),
      m_cbFunc(NULL),
      m_nReportStatus(0)
{

}

UnsTourReportPdf::~UnsTourReportPdf()
{

}

void UnsTourReportPdf::SetFilePath(const char* tarPath, const char* pdfPath)
{
    m_szTarGzPath = std::string(tarPath);
    m_szPdfPath = std::string(pdfPath);
}

int UnsTourReportPdf::Thread()
{
    //提取文件
    int nRet = ExtractFiles();
    if (USR_SUCCESS != nRet)
        return nRet;
    //解析过程
    nRet = HtmlToPdf(m_strXmlPath.c_str(), m_szPdfPath.c_str());

    //删除临时文件
    DelTempFile();

    if (USR_SUCCESS == nRet)
        CallbackSendStatus(ENM_TOUR_REPORT_ANALYSIS_END);
    else
        CallbackSendStatus(ENM_TOUR_REPORT_ANALYSIS_FAILED);

    return USR_ERR_THREAD_STOP;
}


int UnsTourReportPdf::ExtractFiles()
{
    //解压过程
    char szPath[512] = { 0 };
    TcDirTool::GetExePath(szPath, sizeof(szPath)); //获取程序的运行路径
    std::string strDllPath = std::string(szPath);

    std::string strExePath = strDllPath.substr(0, strDllPath.size()) + '\\' + "7z.exe"; // 获取7z.exe的目录
	
	int pos = m_szTarGzPath.find_last_of('\\');
	m_strTarGzFilePath = m_szTarGzPath.substr(0, pos) + '\\';   //.tar.gz 所在的文件夹路径

	int nPos = m_szTarGzPath.find_last_of('\\');
	std::string strTarGzName = m_szTarGzPath.substr(nPos + 1);  //.tar.gz 文件名

    int nSuffixLen = strlen(".tar.gz");
    std::string strFileName = strTarGzName.substr(0, strTarGzName.size() - nSuffixLen); //文件夹名
    m_strXmlFilePath = m_strTarGzFilePath + strFileName;
    DWORD  nRet = 0;
    char szCmd[1024] = { 0 };
    if (TcDirTool::IsDirExist(m_strXmlFilePath.c_str())) //如果文件存在，则删除文件，重新解压
        TcDirTool::rmDir(m_strXmlFilePath.c_str(), true);

    CallbackSendStatus(ENM_TOUR_REPORT_DECOMPRESSING_START); //开始解压回调状态

    sprintf(szCmd, " e \"%s\" -o%s -aoa", m_szTarGzPath.c_str(), m_strTarGzFilePath.c_str());
    // 7z.exe的绝对路径  + e + .tar.gz绝对路径  + -o+绝对路径(不加空格)
    //解压 .tar.gz
    nRet = UnsWinSystem(strExePath.c_str(), szCmd);
    if (USR_SUCCESS != nRet)
    {
        CallbackSendStatus(ENM_TOUR_REPORT_DECOMPRESSING_FAILED); //解压失败回调状态
        return nRet;
    }

    //解压 .tar
    nSuffixLen = strlen(".gz");
    std::string strTarPath = m_strTarGzFilePath + strTarGzName.substr(0, strTarGzName.size() - nSuffixLen);  // tar包路径
    UNS_ZERO(szCmd);
    sprintf(szCmd, "x \"%s\" -o%s -aoa", strTarPath.c_str(), m_strTarGzFilePath.c_str());
    nRet = UnsWinSystem(strExePath.c_str(), szCmd);
    if (USR_SUCCESS != nRet)
    {
        CallbackSendStatus(ENM_TOUR_REPORT_DECOMPRESSING_FAILED); //解压完成回调状态
        return nRet;
    }

    // 删除.tar
    TcDirTool::rmFile(strTarPath.c_str(), true);

    //组装 .xml 全路径
    m_strXmlFileName = strTarGzName.substr(0, strTarGzName.size() - 6) + "xml";
    m_strXmlPath = m_strTarGzFilePath  + strFileName + '\\' + m_strXmlFileName;

    if (USR_SUCCESS != nRet)
    {
        CallbackSendStatus(ENM_TOUR_REPORT_DECOMPRESSING_FAILED);
        return nRet;
    }
    else
    {
        CallbackSendStatus(ENM_TOUR_REPORT_DECOMPRESSING_END); //解压完成回调状态
    }

    return USR_SUCCESS;
}

void TestSaveHtml(const QString& pdfPath, const std::string& html, const QString& qhtml)
{
    QString qstrHtmlGbkPath = pdfPath;
    qstrHtmlGbkPath.replace(".pdf", "_gbk.html");

    QFile qfGbk(qstrHtmlGbkPath);
    qfGbk.open(QFile::WriteOnly | QFile::Truncate);
    qfGbk.write(html.c_str());
    qfGbk.close();

    QString qstrHtmlUnicodePath = pdfPath;
    qstrHtmlUnicodePath.replace(".pdf", "_unicode.html");

    QFile qfUnicode(qstrHtmlUnicodePath);
    qfUnicode.open(QFile::WriteOnly | QFile::Truncate);
    QTextStream ts(&qfUnicode);
    ts << qhtml;
    qfUnicode.close();

    QString qstrHtmlUtf8Path = pdfPath;
    qstrHtmlUtf8Path.replace(".pdf", "_utf8.html");

    QString qhtmlUnicode(qhtml);
    qhtmlUnicode.replace("GB2312", "utf-8");
    QTextCodec* utf8Codec = QTextCodec::codecForName("utf-8");
    QByteArray utf8Html = utf8Codec->fromUnicode(qhtmlUnicode);
    QFile qfUtf8(qstrHtmlUtf8Path);
    qfUtf8.open(QFile::WriteOnly | QFile::Truncate);
    qfUtf8.write(utf8Html);
    qfUtf8.close();
}

int UnsTourReportPdf::HtmlToPdf(const char* xmlPath, const char* pdfPath)
{
    if (NULL == xmlPath || NULL == pdfPath)
        return USR_ERR_SYS_NULL_POINTER;

    UsrTourReportHtml tourReportHtml;
    int nRet = tourReportHtml.ConvertFromTourReportXml(xmlPath);
    if (USR_SUCCESS != nRet)
        return nRet;

    //初始化printer
    int argc = 0;
    QApplication a(argc, NULL);
    QString qstrAppPath = a.applicationDirPath();
    qstrAppPath += QString("/plugins");
    a.addLibraryPath(qstrAppPath);

    QTextCodec* codec = QTextCodec::codecForName("GBK");
    QString qstrPdfPath = codec->toUnicode(pdfPath);
    std::string strHtml(tourReportHtml.Gethtml());
    QString qstrHtml = codec->toUnicode(strHtml.c_str());

    //另存为html文件
    //TestSaveHtml(qstrPdfPath, strHtml, qstrHtml);

    QPrinter printer_html;
    printer_html.setPageSize(QPrinter::A4);
    printer_html.setOutputFormat(QPrinter::PdfFormat);
    printer_html.setOutputFileName(qstrPdfPath);
    printer_html.setPageMargins(15, 15, 15, 0, QPrinter::Point);  //设置pdf的左右上下边距

    //输出文件
    QTextDocument text_document;
    text_document.setHtml(qstrHtml);
    text_document.setPageSize(QSizeF(printer_html.pageRect().size()));
    text_document.print(&printer_html);
    text_document.end();

    return USR_SUCCESS;
}

void UnsTourReportPdf::SetCallbackHandleStatus(funcCallbackReportHandleStatus cbFunc, unsigned int dwUser)
{
    m_cbFunc = cbFunc;
    m_ndwUser = dwUser;
}

void UnsTourReportPdf::CallbackSendStatus(int status)
{
    if (NULL == m_cbFunc)
        return;

    m_cbFunc(status, m_ndwUser);
}

void  UnsTourReportPdf::DelTempFile()
{
    //删除临时文件
    std::string strfilePath = m_szTarGzPath;
    std::string strdelFilepath = strfilePath.substr(0, strfilePath.size() - 7);
    TcDirTool::rmDir(strdelFilepath.c_str(), true);
}

int UnsTourReportPdf::TarGzToXml(const char* tarGzPath)
{
    if (NULL == tarGzPath )
        return USR_ERR_SYS_NULL_POINTER;
    char szPath[512] = { 0 };
    TcDirTool::GetExePath(szPath, sizeof(szPath)); //获取程序的运行路径
    std::string strDllPath = std::string(szPath);
    std::string strExePath = strDllPath + '\\' + "7z.exe"; // 获取7z.exe的目录

    m_szTarGzPath = std::string(tarGzPath);
    char szCmd[512] = { 0 };
    QFileInfo qfileInfo = QFileInfo(m_szTarGzPath.c_str());

    m_strTarGzFilePath = qfileInfo.absolutePath().toStdString() + '\\'; //.tar.gz 所在的文件夹路径
    std::string strTarGzName = qfileInfo.fileName().toStdString();  // .tar.gz 文件名

    //解压.tar.gz  to .tar
    sprintf(szCmd, "e \"%s\"   -o%s -aoa", tarGzPath, m_strTarGzFilePath.c_str());
    int   nRet = UnsWinSystem(strExePath.c_str(), szCmd);
    if (USR_SUCCESS != nRet)
        return USR_ERR_SYS_HANDLE_FAILED;

    //解压.xml文件
    int len = strTarGzName.size() - strlen(".tar.gz");
    std::string strFileName = strTarGzName.substr(0, len);
    std::string strXmlPath = strFileName + '\\' + strFileName + ".xml";
    len = m_szTarGzPath.size() - strlen(".gz");
    std::string strTarPath = m_szTarGzPath.substr(0, len);

    UNS_ZERO(szCmd);
    //7z.exe e E:\USR\win32_bin\TourReport\10站点_20191119_154133.tar   -oE:\USR\win32_bin\TourReport\  10站点_20191119_154133\10站点_20191119_154133.xml
    sprintf(szCmd, "e \"%s\"   -o%s \"%s\" -aoa", strTarPath.c_str(), m_strTarGzFilePath.c_str(), strXmlPath.c_str());
    nRet = UnsWinSystem(strExePath.c_str(), szCmd);

    //删除临时文件
    TcDirTool::rmFile(strTarPath.c_str(), true);
    if (USR_SUCCESS != nRet)
        return USR_ERR_SYS_HANDLE_FAILED;

    ////组装xml全路径
    //std::string strOutxml = m_strTarGzFilePath + strFileName + ".xml";
    //int nLen = strOutxml.size();
    //if (nLen > size)
    //    nLen = size - 1;
    //strncpy(xmlPath, strOutxml.c_str(), nLen);
   
    //xmlPath[nLen] = '\0';

    return USR_SUCCESS;
}