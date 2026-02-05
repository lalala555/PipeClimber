#pragma once
#include "SrodPipeVideoDefine.pb.h"
#include <string>

using namespace std;

class VideoOsdService
{
public:
    VideoOsdService();
    int VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs);
    void SetUser(string userName, string userType);
private:
    int GetVideoOsds(Srod::PipeVideo::VideoOSDList& osds);
    int CreateVideoOsd(Srod::PipeVideo::VideoOSD& osd);
    int DeleteVideoOsd(Srod::PipeVideo::VideoOSD& osd);
    int UpdateVideoOsd(Srod::PipeVideo::VideoOSD& osd);
    bool Load();
    bool Save();
private:
    Srod::PipeVideo::VideoOSDList m_osds;
    string                        m_strFile;
    string                        m_strUserName;
    string                        m_strUserType;
};

