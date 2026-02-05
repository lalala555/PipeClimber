#ifndef _TC_DIR_TOOL_H_
#define _TC_DIR_TOOL_H_

class TcDirTool
{
public:
    TcDirTool(void);
    virtual ~TcDirTool(void);

    static char* GetExePath(char* path, int size);

    static bool IsDirExist(const char* dir);
    static int CreateDir(const char* dir);

    static bool IsFileExist(const char* file);

    static bool rmFile(const char* file, bool forceRm = false);
    static bool rmDir(const char* dirPath, bool forceRm = false);

private:
    TcDirTool(const TcDirTool& p_objTcDirTool);
    TcDirTool& operator=(const TcDirTool& p_objTcDirTool);
};

#endif //_TC_DIR_TOOL_H_