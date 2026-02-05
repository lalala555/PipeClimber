#include "VideoOsdService.h"
#include "JsonFile.h"
#include "SrodError.pb.h"

VideoOsdService::VideoOsdService()
{
    m_strFile = "Osd.json";
}

int VideoOsdService::VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateVideoOsd(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteVideoOsd(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateVideoOsd(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetVideoOsds(outObjs);
        break;
    default:
        break;
    }
    return ret;
}

void VideoOsdService::SetUser(string userName, string userType)
{
    m_strUserName = userName;
    m_strUserType = userType;
}

int VideoOsdService::GetVideoOsds(Srod::PipeVideo::VideoOSDList& osds)
{
    if (!Load())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    if (m_strUserType == "ADMIN")
    {
        osds = m_osds;
        return Srod::Error::SROD_ERR_SUCCESS;
    }

    for (int i = 0; i < m_osds.osds_size(); i++)
    {
        if (m_osds.osds(i).username() == m_strUserName)
        {
            Srod::PipeVideo::VideoOSD* pObj = osds.add_osds();
            *pObj = m_osds.osds(i);
        }
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int VideoOsdService::CreateVideoOsd(Srod::PipeVideo::VideoOSD& osd)
{
    Load();
    for (int i = 0; i < m_osds.osds_size(); i++)
    {
        if (m_osds.osds(i).id() == osd.id())
            return Srod::Error::SROD_ERR_ALREADY_EXIST;
    }
    Srod::PipeVideo::VideoOSD* pObj = m_osds.add_osds();
    *pObj = osd;
    Save();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int VideoOsdService::DeleteVideoOsd(Srod::PipeVideo::VideoOSD& osd)
{
    if (!Load())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::VideoOSD> it = m_osds.osds().begin();
    while (it != m_osds.osds().end())
    {
        if (osd.id() == it->id())
        {
            m_osds.mutable_osds()->erase(it);
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int VideoOsdService::UpdateVideoOsd(Srod::PipeVideo::VideoOSD& osd)
{
    if (!Load())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    for (int i = 0; i < m_osds.osds_size(); i++)
    {
        if (m_osds.osds(i).id() == osd.id())
        {
            *m_osds.mutable_osds()->Mutable(i) = osd;
            Save();
            return Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

bool VideoOsdService::Load()
{
    return JsonFile::Read(m_strFile, &m_osds);
}

bool VideoOsdService::Save()
{
    bool ok = JsonFile::Write(m_strFile, &m_osds);
    return ok;
}

