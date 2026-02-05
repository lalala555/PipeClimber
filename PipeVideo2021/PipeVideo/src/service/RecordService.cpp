#include "RecordService.h"
#include "JsonFile.h"
#include "OSHelper.h"
#include "SrodError.pb.h"
#include "StringHelper.h"


RecordService::RecordService()
{
    m_strRecordFile = "Record.json";
    m_strImageFile = "Image.json";
    m_strBugFile = "Bug.json";
    m_bLoaded = false;

}

void RecordService::SetDataDir(string dataDir)
{
    m_dataDir = dataDir;
}

void RecordService::SetUser(string userName, string userType)
{
    m_strUserName = userName;
    m_strUserType = userType;
}

void RecordService::AddUserFilter(string userName)
{
    bool bFound = false;
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        if (m_vecUserName[i] == userName)
        {
            bFound = true;
            break;
        }
    }
    if (!bFound)
    {
        m_vecUserName.push_back(userName);
        LoadRecord(userName);
        LoadImage(userName);
        LoadBug(userName);
    }
}

int RecordService::GetVideoRecords(Srod::PipeVideo::VideoRecordList& records)
{
    bool ok = true;
    if (m_strUserType != "ADMIN")
    {
        ok = GetVideoRecords(records, m_strUserName);
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
        ok |= GetVideoRecords(records, m_vecUserName[i]);

    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RecordService::GetVideoRecords(Srod::PipeVideo::VideoRecordList& records, string userName)
{
    map<string, Srod::PipeVideo::VideoRecordList>::iterator it = m_mapDirToRecords.begin();
    while (it != m_mapDirToRecords.end())
    {
        string dir = it->first;
        if (dir.find("\\" + userName + "\\") != -1)
        {
            for (int i = 0; i < it->second.records_size(); i++)
            {
                Srod::PipeVideo::VideoRecord* pObj = records.add_records();
                *pObj = it->second.records(i);
            }
        }
        it++;
    }
    return true;
}

int RecordService::CreateVideoRecord(Srod::PipeVideo::VideoRecord& record)
{
    Srod::PipeVideo::VideoRecord temp;
    bool bFound = FindRecordById(record.id(), temp);
    if (bFound)
        return Srod::Error::SROD_ERR_ALREADY_EXIST;

    string dir = m_dataDir + m_strUserName + "\\" + StringHelper::UTF8ToGB(record.title().inspect_location()) + "\\";
    Srod::PipeVideo::VideoRecord* pObj = m_mapDirToRecords[dir].add_records();
    *pObj = record;
    bool ok = SaveRecord(dir);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int RecordService::DeleteVideoRecord(Srod::PipeVideo::VideoRecord& record)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = DeleteVideoRecord(record, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::DeleteVideoRecord(Srod::PipeVideo::VideoRecord& record, string userName)
{
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(record.title().inspect_location()) + "\\";
    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::VideoRecord> it = m_mapDirToRecords[dir].records().begin();
    while (it != m_mapDirToRecords[dir].records().end())
    {
        if (record.id() == it->id())
        {
            m_mapDirToRecords[dir].mutable_records()->erase(it);
            bool ok = SaveRecord(dir);
            DeleteImageOfRecord(record, userName);
            ok = OSHelper::RemoveFile(StringHelper::UTF8ToGB(record.file_name()));
            return  Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateVideoRecord(Srod::PipeVideo::VideoRecord& record)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = UpdateVideoRecord(record, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateVideoRecord(Srod::PipeVideo::VideoRecord& record, string userName)
{
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(record.title().inspect_location()) + "\\";
    for (int i = 0; i < m_mapDirToRecords[dir].records_size(); i++)
    {
        if (m_mapDirToRecords[dir].records(i).id() == record.id())
        {
            *m_mapDirToRecords[dir].mutable_records()->Mutable(i) = record;
            bool ok = SaveRecord(dir);
            return  Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::GetImages(Srod::PipeVideo::ImageList& images)
{
    bool ok = true;
    if (m_strUserType != "ADMIN")
    {
        ok = GetImages(images, m_strUserName);
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
        ok |= GetImages(images, m_vecUserName[i]);

    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RecordService::GetImages(Srod::PipeVideo::ImageList& images, string userName)
{
    map<string, Srod::PipeVideo::ImageList>::iterator it = m_mapDirToImages.begin();
    while (it != m_mapDirToImages.end())
    {
        string dir = it->first;
        if (dir.find("\\" + userName + "\\") != -1)
        {
            for (int i = 0; i < it->second.images_size(); i++)
            {
                Srod::PipeVideo::Image* pObj = images.add_images();
                *pObj = it->second.images(i);
            }
        }
        it++;
    }
    return true;
}

int RecordService::CreateImage(Srod::PipeVideo::Image& image)
{
    Srod::PipeVideo::Image temp;
    bool bFound = FindImageById(image.id(), temp);
    if (bFound)
        return Srod::Error::SROD_ERR_ALREADY_EXIST;
    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + m_strUserName + "\\" + StringHelper::UTF8ToGB(location) + "\\";
    Srod::PipeVideo::Image* pObj = m_mapDirToImages[dir].add_images();
    *pObj = image;
    bool ok = SaveImage(dir);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int RecordService::DeleteImage(Srod::PipeVideo::Image& image)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = DeleteImage(image, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::DeleteImage(Srod::PipeVideo::Image& image, string userName)
{
    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(location) + "\\";

    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::Image> it = m_mapDirToImages[dir].images().begin();
    while (it != m_mapDirToImages[dir].images().end())
    {
        if (image.id() == it->id())
        {
            m_mapDirToImages[dir].mutable_images()->erase(it);
            bool ok = SaveImage(dir);
            DeleteBugOfImage(image, userName);
            ok = OSHelper::RemoveFile(StringHelper::UTF8ToGB(image.file_name()));
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateImage(Srod::PipeVideo::Image& image)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = UpdateImage(image, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateImage(Srod::PipeVideo::Image& image, string userName)
{
    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(location) + "\\";

    for (int i = 0; i < m_mapDirToImages[dir].images_size(); i++)
    {
        if (m_mapDirToImages[dir].images(i).id() == image.id())
        {
            *m_mapDirToImages[dir].mutable_images()->Mutable(i) = image;
            bool ok = SaveImage(dir);
            return Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::GetBugs(Srod::PipeVideo::BugList& bugs)
{
    bool ok = true;
    if (m_strUserType != "ADMIN")
    {
        ok = GetBugs(bugs, m_strUserName);
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
        ok |= GetBugs(bugs, m_vecUserName[i]);

    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RecordService::GetBugs(Srod::PipeVideo::BugList& bugs, string userName)
{
    map<string, Srod::PipeVideo::BugList>::iterator it = m_mapDirToBugs.begin();
    while (it != m_mapDirToBugs.end())
    {
        string dir = it->first;
        if (dir.find("\\" + userName + "\\") != -1)
        {
            for (int i = 0; i < it->second.bugs_size(); i++)
            {
                Srod::PipeVideo::Bug* pObj = bugs.add_bugs();
                *pObj = it->second.bugs(i);
            }
        }
        it++;
    }
    return true;
}

int RecordService::CreateBug(Srod::PipeVideo::Bug& bug)
{
    Srod::PipeVideo::Bug temp;
    bool bFound = FindBugById(bug.id(), temp);
    if (bFound)
        return Srod::Error::SROD_ERR_ALREADY_EXIST;

    Srod::PipeVideo::Image image;
    bFound = FindImageById(bug.image_id(), image);
    if (!bFound)
        return Srod::Error::SROD_ERR_FAILED;

    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + m_strUserName + "\\" + StringHelper::UTF8ToGB(location) + "\\";

    Srod::PipeVideo::Bug* pObj = m_mapDirToBugs[dir].add_bugs();
    *pObj = bug;
    bool ok = SaveBug(dir);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int RecordService::DeleteBug(Srod::PipeVideo::Bug& bug)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = DeleteBug(bug, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::DeleteBug(Srod::PipeVideo::Bug& bug, string userName)
{
    Srod::PipeVideo::Image image;
    bool bFound = FindImageById(bug.image_id(), image);
    if (!bFound)
        return Srod::Error::SROD_ERR_FAILED;

    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(location) + "\\";

    google::protobuf::internal::RepeatedPtrIterator<const Srod::PipeVideo::Bug> it = m_mapDirToBugs[dir].bugs().begin();
    while (it != m_mapDirToBugs[dir].bugs().end())
    {
        if (bug.id() == it->id())
        {
            m_mapDirToBugs[dir].mutable_bugs()->erase(it);
            bool ok = SaveBug(dir);
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        it++;
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateBug(Srod::PipeVideo::Bug& bug)
{
    for (int i = 0; i < (int)m_vecUserName.size(); i++)
    {
        int ret = UpdateBug(bug, m_vecUserName[i]);
        if (ret == Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }
    return  Srod::Error::SROD_ERR_NOT_FOUND;
}

int RecordService::UpdateBug(Srod::PipeVideo::Bug& bug, string userName)
{
    Srod::PipeVideo::Image image;
    bool bFound = FindImageById(bug.image_id(), image);
    if (!bFound)
        return Srod::Error::SROD_ERR_FAILED;

    string location = ParseInspectLocationFromFileName(image.file_name());
    string dir = m_dataDir + userName + "\\" + StringHelper::UTF8ToGB(location) + "\\";

    for (int i = 0; i < m_mapDirToBugs[dir].bugs_size(); i++)
    {
        if (m_mapDirToBugs[dir].bugs(i).id() == bug.id())
        {
            *m_mapDirToBugs[dir].mutable_bugs()->Mutable(i) = bug;
            bool ok = SaveBug(dir);
            return Srod::Error::SROD_ERR_SUCCESS;
        }
    }
    return Srod::Error::SROD_ERR_NOT_FOUND;
}

bool RecordService::LoadRecord(string userName)
{
    vector<string> vecSubDirs;
    OSHelper::FindAllSubDir(m_dataDir + userName + "\\", vecSubDirs);
    for (int i = 0; i < (int)vecSubDirs.size(); i++)
    {
        string dir = m_dataDir + userName + "\\" + vecSubDirs[i] + "\\";
        string strFile = dir + m_strRecordFile;
        Srod::PipeVideo::VideoRecordList& records = m_mapDirToRecords[dir];
        m_bLoaded |= JsonFile::Read(strFile, &records);
    }
    return m_bLoaded;
}

bool RecordService::LoadImage(string userName)
{
    vector<string> vecSubDirs;
    OSHelper::FindAllSubDir(m_dataDir + userName + "\\", vecSubDirs);
    for (int i = 0; i < (int)vecSubDirs.size(); i++)
    {
        string dir = m_dataDir + userName + "\\" + vecSubDirs[i] + "\\";
        string strFile = dir + m_strImageFile;
        Srod::PipeVideo::ImageList& images = m_mapDirToImages[dir];
        m_bLoaded |= JsonFile::Read(strFile, &images);
    }
    return m_bLoaded;
}

bool RecordService::LoadBug(string userName)
{
    vector<string> vecSubDirs;
    OSHelper::FindAllSubDir(m_dataDir + userName + "\\", vecSubDirs);
    for (int i = 0; i < (int)vecSubDirs.size(); i++)
    {
        string dir = m_dataDir + userName + "\\" + vecSubDirs[i] + "\\";
        string strFile = dir + m_strBugFile;
        Srod::PipeVideo::BugList& bugs = m_mapDirToBugs[dir];
        m_bLoaded |= JsonFile::Read(strFile, &bugs);
    }
    return m_bLoaded;
}

bool RecordService::SaveRecord(string dir)
{
    bool ok = true;
    string strFile = dir + m_strRecordFile;
    ok = JsonFile::Write(strFile, &m_mapDirToRecords[dir]);
    return ok;
}

bool RecordService::SaveImage(string dir)
{
    bool ok = true;
    string strFile = dir + m_strImageFile;
    ok = JsonFile::Write(strFile, &m_mapDirToImages[dir]);
    return ok;
}

bool RecordService::SaveBug(string dir)
{
    bool ok = true;
    string strFile = dir + m_strBugFile;
    ok = JsonFile::Write(strFile, &m_mapDirToBugs[dir]);
    return ok;
}

bool RecordService::FindRecordById(string id, Srod::PipeVideo::VideoRecord& record)
{
    map<string, Srod::PipeVideo::VideoRecordList>::iterator it = m_mapDirToRecords.begin();
    while (it != m_mapDirToRecords.end())
    {
        for (int i = 0; i < it->second.records_size(); i ++)
        {
            if (it->second.records(i).id() == id)
            {
                record = it->second.records(i);
                return true;
            }
        }
        it++;
    }
    return false;
}

bool RecordService::FindImageById(string id, Srod::PipeVideo::Image& image)
{
    map<string, Srod::PipeVideo::ImageList>::iterator it = m_mapDirToImages.begin();
    while (it != m_mapDirToImages.end())
    {
        for (int i = 0; i < it->second.images_size(); i++)
        {
            if (it->second.images(i).id() == id)
            {
                image = it->second.images(i);
                return true;
            }
        }
        it++;
    }
    return false;
}

bool RecordService::FindBugById(string id, Srod::PipeVideo::Bug& bug)
{
    map<string, Srod::PipeVideo::BugList>::iterator it = m_mapDirToBugs.begin();
    while (it != m_mapDirToBugs.end())
    {
        for (int i = 0; i < it->second.bugs_size(); i++)
        {
            if (it->second.bugs(i).id() == id)
            {
                bug = it->second.bugs(i);
                return true;
            }
        }
        it++;
    }
    return false;
}

std::string RecordService::ParseInspectLocationFromFileName(string fileName)
{
    string dir = fileName.substr(0, fileName.rfind('\\'));
    int pos = dir.rfind('\\');
    string location = dir.substr(pos + 1);
    return location;
}

int RecordService::DeleteImageOfRecord(Srod::PipeVideo::VideoRecord& record, string userName)
{
    Srod::PipeVideo::ImageList images;
    Srod::PipeVideo::Image image;
    bool ok = FindImagesByVideoId(images, record.id());
    for (int i = 0; i < images.images_size(); i++)
    {
        image = images.images(i);
        DeleteImage(image, userName);
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RecordService::FindImagesByVideoId(Srod::PipeVideo::ImageList& images, string videoId)
{
    map<string, Srod::PipeVideo::ImageList>::iterator it = m_mapDirToImages.begin();
    while (it != m_mapDirToImages.end())
    {
        for (int i = 0; i < it->second.images_size(); i++)
        {
            if (it->second.images(i).video_id() == videoId)
            {
                Srod::PipeVideo::Image* pImage = images.add_images();
                *pImage = it->second.images(i);
            }
        }
        it++;
    }
    return true;
}

int RecordService::DeleteBugOfImage(Srod::PipeVideo::Image& image, string userName)
{
    Srod::PipeVideo::BugList bugs;
    Srod::PipeVideo::Bug bug;
    bool ok = FindBugsByImageId(bugs, image.id());
    for (int i = 0; i < bugs.bugs_size(); i++)
    {
        bug = bugs.bugs(i);
        DeleteBug(bug, userName);
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RecordService::FindBugsByImageId(Srod::PipeVideo::BugList& bugs, string imageId)
{
    map<string, Srod::PipeVideo::BugList>::iterator it = m_mapDirToBugs.begin();
    while (it != m_mapDirToBugs.end())
    {
        for (int i = 0; i < it->second.bugs_size(); i++)
        {
            if (it->second.bugs(i).image_id() == imageId)
            {
                Srod::PipeVideo::Bug* pBug = bugs.add_bugs();
                *pBug = it->second.bugs(i);
            }
        }
        it++;
    }
    return true;
}

int RecordService::VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateVideoRecord(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteVideoRecord(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateVideoRecord(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetVideoRecords(outObjs);
        break;
    default:
        break;
    }
    return ret;
}

int RecordService::ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateImage(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteImage(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateImage(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetImages(outObjs);
        break;
    default:
        break;
    }
    return ret;
}

int RecordService::BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    switch (opType)
    {
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE:
        ret = CreateBug(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE:
        ret = DeleteBug(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE:
        ret = UpdateBug(inObj);
        break;
    case Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY:
        ret = GetBugs(outObjs);
        break;
    default:
        break;
    }
    return ret;
}
