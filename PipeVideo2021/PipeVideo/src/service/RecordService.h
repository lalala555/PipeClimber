#pragma once
#include <string>
#include "SrodPipeVideoDefine.pb.h"

using namespace std;

class RecordService
{
public:
    RecordService();
    int VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs);
    int ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs);
    int BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs);
    void SetDataDir(string dataDir);
    void SetUser(string userName, string userType);
    void AddUserFilter(string userName);
private:
    int GetVideoRecords(Srod::PipeVideo::VideoRecordList& records);
    bool GetVideoRecords(Srod::PipeVideo::VideoRecordList& records, string userName);
    int CreateVideoRecord(Srod::PipeVideo::VideoRecord& record);
    int DeleteVideoRecord(Srod::PipeVideo::VideoRecord& record);
    int DeleteVideoRecord(Srod::PipeVideo::VideoRecord& record, string userName);
    int UpdateVideoRecord(Srod::PipeVideo::VideoRecord& record);
    int UpdateVideoRecord(Srod::PipeVideo::VideoRecord& record, string userName);
    int GetImages(Srod::PipeVideo::ImageList& images);
    bool GetImages(Srod::PipeVideo::ImageList& images, string userName);
    int CreateImage(Srod::PipeVideo::Image& image);
    int DeleteImage(Srod::PipeVideo::Image& image);
    int DeleteImage(Srod::PipeVideo::Image& image, string userName);
    int UpdateImage(Srod::PipeVideo::Image& image);
    int UpdateImage(Srod::PipeVideo::Image& image, string userName);
    int GetBugs(Srod::PipeVideo::BugList& bugs);
    bool GetBugs(Srod::PipeVideo::BugList& bugs, string userName);
    int CreateBug(Srod::PipeVideo::Bug& bug);
    int DeleteBug(Srod::PipeVideo::Bug& bug);
    int DeleteBug(Srod::PipeVideo::Bug& bug, string userName);
    int UpdateBug(Srod::PipeVideo::Bug& bug);
    int UpdateBug(Srod::PipeVideo::Bug& bug, string userName);
    bool LoadRecord(string userName);
    bool LoadImage(string userName);
    bool LoadBug(string userName);
    bool SaveRecord(string dir);
    bool SaveImage(string dir);
    bool SaveBug(string dir);
    bool FindRecordById(string id, Srod::PipeVideo::VideoRecord& record);
    bool FindImageById(string id, Srod::PipeVideo::Image& image);
    bool FindBugById(string id, Srod::PipeVideo::Bug& bug);
    string ParseInspectLocationFromFileName(string fileName);
    int DeleteImageOfRecord(Srod::PipeVideo::VideoRecord& record, string userName);
    bool FindImagesByVideoId(Srod::PipeVideo::ImageList& images, string videoId);
    int DeleteBugOfImage(Srod::PipeVideo::Image& image, string userName);
    bool FindBugsByImageId(Srod::PipeVideo::BugList& bugs, string imageId);
private:
    map<string, Srod::PipeVideo::VideoRecordList> m_mapDirToRecords;
    map<string, Srod::PipeVideo::ImageList>       m_mapDirToImages;
    map<string, Srod::PipeVideo::BugList>         m_mapDirToBugs;
    string                                        m_strRecordFile;
    string                                        m_strImageFile;
    string                                        m_strBugFile;
    string                                        m_strUserName;
    string                                        m_strUserType;
    vector<string>                                m_vecUserName;
    string                                        m_dataDir;
    bool                                          m_bLoaded;
};

