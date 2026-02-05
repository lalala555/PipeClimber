#include "Playback.h"
#include "SrodError.pb.h"


Playback* Playback::m_instance = nullptr;

Playback::Playback()
{
    m_Player = nullptr;
}

Playback* Playback::InitInstance()
{
    m_instance = new Playback();
    return m_instance;
}

Playback* Playback::GetInstance()
{
    return m_instance;
}

int Playback::InitPlayer(unsigned long wndId, lpMediaPlaybackCallback lpCallback, void* pUser)
{
    m_Player = new VlcPlayer(wndId, lpCallback, pUser);
    return 0;
}

void Playback::UninitPlayer()
{
    if (m_Player != nullptr)
    {
        delete m_Player;
        m_Player = nullptr;
    }
    delete m_instance;
    m_instance = nullptr;
}

int Playback::StartPlay(char* fileName)
{
    if (m_Player == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;
    int ret = m_Player->StartPlay(fileName);
    return ret;
}

int Playback::StopPlay()
{
    if (m_Player == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = m_Player->StopPlay();
    return ret;
}

int Playback::Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap)
{
    if (m_Player == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;
    string file;
    if (fileName == nullptr || strcmp(fileName, "") == 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    int ret = m_Player->Snapshot(fileName, snap);
    return ret;
}

int Playback::PlayCtrl(Srod::Playback::PlaybackCtrlParam ctrl)
{
    if (m_Player == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = m_Player->PlayCtrl(ctrl);
    return ret;
}
