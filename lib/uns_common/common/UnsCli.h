#ifndef _UNS_CLI_H_
#define _UNS_CLI_H_

#ifndef WIN32

#include <string>
#include <map>
#include <vector>
#include "TcUnsThread.h"

typedef std::vector<std::string> StringVec;

typedef void (*funcCliHandle)(const StringVec& argv);

class UnsCliEntity
{
public:
    UnsCliEntity(const char* cmd, const char* help, funcCliHandle handle);
    ~UnsCliEntity();

    UnsCliEntity(const UnsCliEntity& cliEntity);
    UnsCliEntity& operator=(const UnsCliEntity& cliEntity);

    std::string GetCmd()const;
    std::string GetHelp()const;
    void runCmd(const StringVec& argv);

private:
    std::string     m_strCmd;
    std::string     m_strHelp;
    funcCliHandle   m_funcCliHandle;
};
typedef std::map<std::string, UnsCliEntity> UnsCliEntityMap;

class UnsCli : public TcUnsThread
{
public:
    static UnsCli* GetInstance();
    virtual ~UnsCli(void);

    void Init(const char* prefix, bool enable, int timeoutMsc = 100);
    char AddCmd(const UnsCliEntity& cliEntity);
    void OutputHelp();
private:
    virtual int Thread();
    int Handle(int timeoutMsc = 1000);
    int HandleCli(char* cmdBuff, int cmdLen);

private:
    UnsCli(void);
    UnsCli(const UnsCli& p_objUnsCli);
    UnsCli& operator=(const UnsCli& p_objUnsCli);

private:
    char                m_szPrefix[16];
    char                m_nPrefixLen;
    int                 m_nTimeoutMsc;

    UnsCliEntityMap     m_cliEntityMap;
    bool                m_bEnable;
};

#define UNS_CLI_ADD_CMD(name, help, func) \
    char g_cli_##name = UnsCli::GetInstance()->AddCmd(UnsCliEntity(#name, help, func))

#endif
#endif //_UNS_CLI_H_

