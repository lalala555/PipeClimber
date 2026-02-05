#include "LocalUserService.h"
#include "JsonFile.h"
#include "SrodError.pb.h"

string USER_ADMIN = "ADMIN";
string USER_USER = "USER";
string USER_ANONYMOUS_USER = "ANONYMOUS_USER";

LocalUserService::LocalUserService()
{
    m_strFile = "User.json";
    m_bLoaded = false;
    m_bLogined = false;

    Load();
}

bool LocalUserService::GetAnonymousUser(Srod::PipeVideo::User& user)
{
    for (int i = 0; i < m_users.users_size(); i++)
    {
        if (m_users.users(i).user_type() == USER_ANONYMOUS_USER)
        {
            user = m_users.users(i);
            return true;
        }
    }
    return false;
}

bool LocalUserService::CreateAnonymousUser(string userName)
{
    Srod::PipeVideo::User user;
    user.set_id(userName);
    user.set_username(USER_ANONYMOUS_USER);
    user.set_password(userName);
    user.set_user_type(USER_ANONYMOUS_USER);
    user.set_real_name(userName);
    user.set_nick_name(userName);
    CreateUser(user);
    return true;
}

int LocalUserService::GetUsers(Srod::PipeVideo::UserList& users)
{
    users = m_users;
    return 0;
}

int LocalUserService::CreateUser(Srod::PipeVideo::User& user)
{
    for (int i = 0; i < m_users.users_size(); i++)
    {
        if ((m_users.users(i).id() == user.id()) || (m_users.users(i).username() == user.username()))
            return Srod::Error::SROD_ERR_ALREADY_EXIST;
    }
    Srod::PipeVideo::User* pObj = m_users.add_users();
    *pObj = user;
    Save();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int LocalUserService::DeleteUser(Srod::PipeVideo::User& user)
{
    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::User> it = m_users.users().begin();
    while (it != m_users.users().end())
    {
        if (user.id() == it->id())
        {
            m_users.mutable_users()->erase(it);
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int LocalUserService::UpdateUser(Srod::PipeVideo::User& user)
{
    for (int i = 0; i < m_users.users_size(); i++)
    {
        if (m_users.users(i).id() == user.id())
        {
            *m_users.mutable_users()->Mutable(i) = user;
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

bool LocalUserService::Load()
{
    if (m_bLoaded)
        return true;

    m_bLoaded = JsonFile::Read(m_strFile, &m_users);
    if (!m_bLoaded)
    {
        CreateAdminUser();
        m_bLoaded = true;
    }
    return m_bLoaded;
}

bool LocalUserService::Save()
{
    bool ok = JsonFile::Write(m_strFile, &m_users);
    return ok;
}

void LocalUserService::CreateAdminUser()
{
    Srod::PipeVideo::User user;
    user.set_id("admin");
    user.set_username("admin");
    user.set_password("123456");
    user.set_user_type(USER_ADMIN);
    user.set_real_name("admin");
    user.set_nick_name("admin");
    CreateUser(user);
}

int LocalUserService::Login(string userName, string password)
{
    for (int i = 0; i < m_users.users_size(); i++)
    {
        if ((m_users.users(i).username() == userName))
        {
            if (m_users.users(i).password() == password)
            {
                m_loginUser = m_users.users(i);
                m_bLogined = true;
                return Srod::Error::SROD_ERR_SUCCESS;
            }
            else
                return Srod::Error::SROD_ERR_WRONG_PASSWORD;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

bool LocalUserService::Logout()
{
    m_loginUser.Clear();
    m_bLogined = false;
    return true;
}

int LocalUserService::UserOperation(int opType, Srod::PipeVideo::User& inObj, Srod::PipeVideo::UserList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateUser(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteUser(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateUser(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetUsers(outObjs);
        break;
    default:
        break;
    }
    return ret;
}

bool LocalUserService::GetLoginUser(Srod::PipeVideo::User& user)
{
    if (!m_bLogined)
        return false;
    user = m_loginUser;
    return true;
}

