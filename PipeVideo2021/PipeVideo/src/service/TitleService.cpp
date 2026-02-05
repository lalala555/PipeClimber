#include "TitleService.h"
#include "JsonFile.h"
#include "SrodError.pb.h"

TitleService::TitleService()
{
    m_strFile = "Title.json";
    m_bLoaded = false;

    Load();
}
int TitleService::TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateTitle(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteTitle(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateTitle(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetTitles(outObjs);
        break;
    default:
        break;
    }
    return ret;
}

bool TitleService::GetCurrentTitle(Srod::PipeVideo::Title& curTitle)
{
    curTitle = m_curTitle;
    return true;
}

bool TitleService::SetCurrentTitle(Srod::PipeVideo::Title& curTitle)
{
    m_curTitle = curTitle;
    return true;
}

bool TitleService::GetTitle(string id, Srod::PipeVideo::Title& title)
{
    bool bFound = false;
    for (int i = 0; i < m_titles.titles_size(); i++)
    {
        if (m_titles.titles(i).id() == id)
        {
            title = m_titles.titles(i);
            return true;
        }
    }
    return false;
}

void TitleService::SetUser(string userName, string userType)
{
    m_strUserName = userName;
    m_strUserType = userType;
}


int TitleService::GetTitles(Srod::PipeVideo::TitleList& titles)
{
    if (m_strUserType == "ADMIN")
    {
        titles = m_titles;
        return Srod::Error::SROD_ERR_SUCCESS;
    }

    for (int i = 0; i < m_titles.titles_size(); i++)
    {
        if (m_titles.titles(i).username() == m_strUserName)
        {
            Srod::PipeVideo::Title* pObj = titles.add_titles();
            *pObj = m_titles.titles(i);
        }
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int TitleService::CreateTitle(Srod::PipeVideo::Title& title)
{
    for (int i = 0; i < m_titles.titles_size(); i++)
    {
        if (m_titles.titles(i).id() == title.id())
            return Srod::Error::SROD_ERR_ALREADY_EXIST;
    }
    Srod::PipeVideo::Title* pObj = m_titles.add_titles();
    *pObj = title;
    Save();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int TitleService::DeleteTitle(Srod::PipeVideo::Title& title)
{
    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::Title> it = m_titles.titles().begin();
    while (it != m_titles.titles().end())
    {
        if (title.id() == it->id())
        {
            m_titles.mutable_titles()->erase(it);
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int TitleService::UpdateTitle(Srod::PipeVideo::Title& title)
{
    for (int i = 0; i < m_titles.titles_size(); i++)
    {
        if (m_titles.titles(i).id() == title.id())
        {
            *m_titles.mutable_titles()->Mutable(i) = title;
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

bool TitleService::Load()
{
    if (m_bLoaded)
        return true;

    m_bLoaded = JsonFile::Read(m_strFile, &m_titles);
    return m_bLoaded;
}

bool TitleService::Save()
{
    bool ok = JsonFile::Write(m_strFile, &m_titles);
    return ok;
}

