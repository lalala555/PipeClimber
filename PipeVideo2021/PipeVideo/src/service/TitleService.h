#pragma once
#include "SrodPipeVideoDefine.pb.h"
#include <string>

using namespace std;

class TitleService
{
public:
    TitleService();
    int TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs);
    bool GetCurrentTitle(Srod::PipeVideo::Title& curTitle);
    bool SetCurrentTitle(Srod::PipeVideo::Title& curTitle);
    bool GetTitle(string id, Srod::PipeVideo::Title& title);
    void SetUser(string userName, string userType);
private:
    int GetTitles(Srod::PipeVideo::TitleList& titles);
    int CreateTitle(Srod::PipeVideo::Title& title);
    int DeleteTitle(Srod::PipeVideo::Title& title);
    int UpdateTitle(Srod::PipeVideo::Title& title);
    bool Load();
    bool Save();
private:
    Srod::PipeVideo::TitleList m_titles;
    Srod::PipeVideo::Title     m_curTitle;
    string                     m_strFile;
    string                     m_strUserName;
    string                     m_strUserType;
    bool                       m_bLoaded;
};

