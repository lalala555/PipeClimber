#include "TcDirTool.h"
#include <string.h>
#include "USRError.h"
#include <stdio.h>
#include "UsrCommonConst.h"


#if (defined(WIN32) || defined(_WIN32_WCE))
    #include "windows.h"
#else
    #include<unistd.h>
    #include <sys/stat.h>
    #include <dirent.h>
#endif

TcDirTool::TcDirTool(void)
{
}

TcDirTool::~TcDirTool(void)
{
}

char* TcDirTool::GetExePath(char* path, int size)
{
#if (defined(WIN32) || defined(_WIN32_WCE))
    if (!GetModuleFileName(NULL, path, size))
    {
        printf("GetModuleFileName failed (%d)\n", GetLastError());
        return NULL;
    }
    char* name = strrchr(path, '\\');
    if (NULL != name)
        name[0] = '\0';

    return path;
#else
    return getcwd(path, size);
#endif
}

bool TcDirTool::IsDirExist(const char* dir)
{
#if (defined(WIN32) || defined(_WIN32_WCE))
    if (GetFileAttributes(dir) == 0xffffffff)
        return false;
    // 	wchar_t wsdir[1024] = {0};
    // 	::MultiByteToWideChar(CP_UTF8, 0, dir, strlen(dir), wsdir, 1024);
    // 	if(GetFileAttributes(wsdir) == 0xffffffff)
    // 	{
    // 		return false;
    // 	}
#else
    if (access(dir, F_OK) != 0)
        return false;
#endif
    return true;
}

int TcDirTool::CreateDir(const char* dir)
{
    if (IsDirExist(dir))
        return USR_SUCCESS;

    char szTmpDir[1024] = {0};
    int nPos = 0;

    char* pEnd = (char*)dir;

#if (defined(WIN32) || defined(_WIN32_WCE))
    wchar_t wsdir[1024] = {0};
#endif

    while (pEnd)
    {
        pEnd = strchr(pEnd, SPLIT_CHAR);
        if (NULL != pEnd)
        {
            pEnd += 1;
            strncpy(szTmpDir, dir, pEnd - dir);
        }
        else
            strcpy(szTmpDir, dir);

        if (IsDirExist(szTmpDir))
            continue;

#if (defined(WIN32) || defined(_WIN32_WCE))
        //::MultiByteToWideChar(CP_UTF8, 0, szTmpDir, strlen(szTmpDir), wsdir, 1024);
        //CreateDirectory(wsdir, NULL);
        CreateDirectory(szTmpDir, NULL);
#else
        mkdir(szTmpDir, S_IREAD | S_IWRITE);
#endif
    }

    if (!IsDirExist(dir))
        return USR_ERR_CREATE_DIR_FAILED;

    return USR_SUCCESS;
}

bool TcDirTool::IsFileExist(const char* file)
{
#if (defined(WIN32) || defined(_WIN32_WCE))
    if (GetFileAttributes(file) == 0xffffffff)
        return false;
    // 	wchar_t wsdir[1024] = {0};
    // 	::MultiByteToWideChar(CP_UTF8, 0, file, strlen(file), wsdir, 1024);
    // 	if(GetFileAttributes(wsdir) == 0xffffffff)
    // 	{
    // 		return false;
    // 	}
#else
    if (access(file, F_OK) != 0)
        return false;
#endif
    return true;
}

bool TcDirTool::rmFile(const char* file, bool forceRm)
{
#if (defined(WIN32) || defined(_WIN32_WCE))
    if (forceRm)
        SetFileAttributes(file, FILE_ATTRIBUTE_NORMAL);
    if (!DeleteFile(file))
        return false;
    // 	wchar_t wsfile[1024] = {0};
    // 	::MultiByteToWideChar(CP_UTF8, 0, file, strlen(file), wsfile, 1024);
    //
    // 	if (forceRm)
    // 		SetFileAttributes(wsfile,FILE_ATTRIBUTE_NORMAL);
    // 	if (!DeleteFile(wsfile))
    // 		return false;
#else
    if (remove(file) != 0)
        return false;
#endif
    return true;
}

#include <string>
bool TcDirTool::rmDir(const char* dirPath, bool forceRm)
{
#if (defined(WIN32) || defined(_WIN32_WCE))
    TCHAR szFind[MAX_PATH] = { 0 };
    std::string wcsTmpDirPath(dirPath);
    //utf82wchar(dirPath, wcsTmpDirPath);
    lstrcpy(szFind, wcsTmpDirPath.c_str());
    lstrcat(szFind, "\\");
    lstrcat(szFind, "*.*"); // 找所有文件
    WIN32_FIND_DATA wfd;
    HANDLE hFind = FindFirstFile(szFind, &wfd);
    if (hFind == INVALID_HANDLE_VALUE) // 如果没有找到或查找失败
        return false;
    do
    {
        if (wfd.cFileName[0] == '.')
            continue; // 过滤这两个目录

        TCHAR szFileName[MAX_PATH] = { 0 };
        wsprintf(szFileName, "%s%s%s", wcsTmpDirPath.c_str(), "\\", wfd.cFileName);

        std::string strTmpFileName(szFileName);
        //wchar2utf8(szFileName, strTmpFileName);

        if (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            if (!rmDir(strTmpFileName.c_str(), forceRm))
                return false;
        }
        else
        {
            if (!rmFile(strTmpFileName.c_str(), forceRm))
                return false;
        }
    }
    while (FindNextFile(hFind, &wfd));
    FindClose(hFind); // 关闭查找句柄
    RemoveDirectory(wcsTmpDirPath.c_str());
    return true;
#else
    DIR* dir = ::opendir(dirPath);
    if (dir == NULL)
    {
        printf("open dir(%s) error\n", dirPath);
        return true;
    }
    while (true)
    {
        struct dirent* ptr = ::readdir(dir);
        if (ptr == NULL)
            break;
        if (ptr->d_name[0] == '.')
            continue;

        char szFileName[256] = { 0 };
        int nPos = 0;
        sprintf(szFileName, "%s%c%s", dirPath, SPLIT_CHAR, ptr->d_name);
        bool bIsDir = false;
        if (DT_REG == ptr->d_type) //若该文件为一个文件
            bIsDir = false;
        else if (DT_DIR == ptr->d_type)
            bIsDir = true;
        else if (DT_UNKNOWN == ptr->d_type)
        {
            struct stat buf;
            stat(szFileName, &buf);
            if (S_ISREG(buf.st_mode)) //是否为一般文件
                bIsDir = false;
            else if (S_ISDIR(buf.st_mode))
                bIsDir = true;
        }
        if (!bIsDir) //若该文件为一个文件
        {
            if (!rmFile(szFileName))
            {
                closedir(dir);
                return false;
            }
        }
        else
        {
            if (!rmDir(szFileName))
            {
                closedir(dir);
                return false;
            }
        }
    }
    closedir(dir);
    ::rmdir(dirPath);
    return true;
#endif
}