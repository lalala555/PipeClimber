#include "mainwindow.h"
#include <QSharedMemory>

#include <winsock2.h>
#include <windows.h>
#include <DbgHelp.h>
#include <QDateTime>
#include <QMessageBox>//程序异常捕获
#include <QApplication>
#include <QDir>
#include <QDebug>
#include <warningdialog.h>
//#include "vld.h"
#pragma comment(lib, "Dbghelp.lib")
LONG  ApplicationCrashHandler(EXCEPTION_POINTERS *pException)
{
    // 初始化dump文件夹
    QString logFilePath = QCoreApplication::applicationDirPath() + "/DumpCrashes/";
    QDir dstDir(logFilePath);
    if(!dstDir.exists())
    {
        if(!dstDir.mkpath(logFilePath))
        {
            qDebug()<<__FILE__<<__LINE__<<"创建DumpCrashes文件夹失败！";
        }
    }
    //创建Dump文件
    QString dumpFileName = logFilePath + QDateTime::currentDateTime().toString("yyyyMMddhhmmss") + ".dmp";
    HANDLE hDumpFile = CreateFile((LPCWSTR)(dumpFileName.toStdWString().c_str()), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if(hDumpFile != INVALID_HANDLE_VALUE)
    {
        //Dump信息
        MINIDUMP_EXCEPTION_INFORMATION dumpInfo;
        dumpInfo.ExceptionPointers = pException;dumpInfo.ThreadId = GetCurrentThreadId();dumpInfo.ClientPointers = TRUE;
        //写入Dump文件内容
        MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hDumpFile, (MINIDUMP_TYPE)(MiniDumpWithDataSegs | MiniDumpWithProcessThreadData | MiniDumpWithUnloadedModules), &dumpInfo, NULL, NULL);}
    //这里弹出一个错误对话框并退出程序
    EXCEPTION_RECORD* record = pException->ExceptionRecord;
    QString errCode(QString::number(record->ExceptionCode,16));
    QString errAddr(QString::number((uint)record->ExceptionAddress,16));
    WarningDialog * dlg = new WarningDialog();
    dlg->SetBody(QString(QObject::tr("程序异常崩溃捕获! \nerrCode: %1 \nerrAddr: %2")).arg(errCode.toStdString().c_str()).arg(errAddr.toStdString().c_str()));
    dlg->SetTitle(QObject::tr("错误"));
    dlg->exec();
  //  QMessageBox::critical(NULL,"错误",QString("程序异常崩溃捕获! \nerrCode: %1 \nerrAddr: %2").arg(errCode.toStdString().c_str()).arg(errAddr.toStdString().c_str()));
    return EXCEPTION_EXECUTE_HANDLER;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //设置崩溃日志
    SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)ApplicationCrashHandler);
    //捕获构造完成之后的异常return a.exec();
    QSharedMemory shared_memory;
    shared_memory.setKey(QString("PipeClimber"));
    if(shared_memory.attach())
        return 0;
    if(shared_memory.create(1))
    {
        MainWindow w;
        QIcon icon = QIcon("./icon/app.ico");
        w.setWindowIcon(icon);
        w.setWindowTitle("PipeClimber");
       w.show();
       w.ShowAfter();
       if(w.m_ret == 2)
      {
          w.close();
         a.closeAllWindows();
     //      return 0;
      }
       else
     {
          SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)ApplicationCrashHandler);
          return a.exec();
       }
    }
    return 0;
}
