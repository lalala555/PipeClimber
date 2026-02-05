#ifndef PLUGINLOCALSETTING_H
#define PLUGINLOCALSETTING_H

#include <windows.h>
class PluginLocalSetting
{
public:
    static PluginLocalSetting* getInstance();
    ~PluginLocalSetting();

    void setSnapshotPath(char* path);
    char* getSnapshotPath();

    void setSnapshotOpenFlag(bool flag);
    bool getSnapshotOpenFlag();

    void saveConfig();
private:
    PluginLocalSetting();
    void defaultConfig();
    void loadConfig();

private:
    char            m_nConfigFile[MAX_PATH];
    char            m_szSnapshotPath[MAX_PATH];
    bool            m_bSnapshotOpen;
};

#endif // PLUGINLOCALSETTING_H
