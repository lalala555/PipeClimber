#pragma once
#include <string>

#include "SrodPipeVideoDefine.pb.h"

using namespace std;

class LocalUserService
{
public:
    LocalUserService();
    bool GetAnonymousUser(Srod::PipeVideo::User& user);
    bool CreateAnonymousUser(string userName);
    int Login(string userName, string password);
    bool Logout();
    int UserOperation(int opType, Srod::PipeVideo::User& inObj, Srod::PipeVideo::UserList& outObjs);
    bool GetLoginUser(Srod::PipeVideo::User& user);
private:
    int GetUsers(Srod::PipeVideo::UserList& users);
    int CreateUser(Srod::PipeVideo::User& user);
    int DeleteUser(Srod::PipeVideo::User& user);
    int UpdateUser(Srod::PipeVideo::User& user);
    bool Load();
    bool Save();
    void CreateAdminUser();
private:
    string                    m_strFile;
    Srod::PipeVideo::UserList m_users;
    Srod::PipeVideo::User     m_loginUser;
    bool                      m_bLogined;
    bool                      m_bLoaded;
};

