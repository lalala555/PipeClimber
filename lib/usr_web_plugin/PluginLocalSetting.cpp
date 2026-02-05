#include "PluginLocalSetting.h"
#include "UsrWebPluginCommon.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <atlconv.h>

#define ITEM_snapshotPath   "snapshotPath"
#define ITEM_snapshotOpen   "snapshotOpen"

PluginLocalSetting* PluginLocalSetting::getInstance()
{
    static PluginLocalSetting setting;
    return &setting;
}

PluginLocalSetting::PluginLocalSetting()
{
    memset(m_szSnapshotPath, 0, MAX_PATH);
    m_bSnapshotOpen = true;

    sprintf(m_nConfigFile, "%s\\local.ini", GetSelfModuleHandlePath());
    PluginOutputDebug("%s %d %p SnapshotOpen:%d %d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen, GetCurrentThreadId());
    loadConfig();
}

PluginLocalSetting::~PluginLocalSetting()
{

}
void PluginLocalSetting::defaultConfig()
{
    sprintf(m_szSnapshotPath, "%s\\picture", GetSelfModuleHandlePath());
    m_bSnapshotOpen = true;
    PluginOutputDebug("%s %d %p SnapshotOpen:%d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen);
    saveConfig();
}
void PluginLocalSetting::saveConfig()
{
    QFile configFile(m_nConfigFile);
    configFile.open(QIODevice::ReadWrite | QIODevice::Truncate);

    QString qstr;
    qstr.sprintf("%d", m_bSnapshotOpen);
    QTextStream in(&configFile);

    PluginOutputDebug("%s %d %p SnapshotOpen:%d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen);

    in<<ITEM_snapshotPath<<"="<<m_szSnapshotPath<<"\r\n";
    in<<ITEM_snapshotOpen<<"="<<qstr<<"\r\n";

    configFile.close();

    USES_CONVERSION; 
    CreateDirectory(A2CW(m_szSnapshotPath), NULL);
}

void PluginLocalSetting::loadConfig()
{
    QFile configFile(m_nConfigFile);
    if (!configFile.exists())
    {
        defaultConfig();
        return ;
    }

    configFile.open(QIODevice::ReadOnly);

    QTextStream out(&configFile);
    QString allConfig = out.readAll();
    QStringList configItemList = allConfig.split("\r\n");
    bool bFind = false;
    for (int i = 0; i < configItemList.size(); ++i)
    {
        QString configItem = configItemList.at(i);
        QStringList itemList = configItem.split('=');
        if (2 != itemList.size())
            continue;

        if (!itemList.at(0).compare(ITEM_snapshotPath))
        {
            strcpy(m_szSnapshotPath, itemList.at(1).toAscii().data());
            continue;
        }
        if (!itemList.at(0).compare(ITEM_snapshotOpen))
        {
            m_bSnapshotOpen = itemList.at(1).toInt();
            PluginOutputDebug("%s %d %p SnapshotOpen:%d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen);
            continue;
        }
    }
}

void PluginLocalSetting::setSnapshotPath(char* path)
{
    if (0 == strcmp(m_szSnapshotPath, path))
        return ;

    strcpy(m_szSnapshotPath, path);
}
char* PluginLocalSetting::getSnapshotPath()
{
    return m_szSnapshotPath;
}

void PluginLocalSetting::setSnapshotOpenFlag(bool flag)
{
    if (m_bSnapshotOpen == flag)
        return ;
    m_bSnapshotOpen = flag;
    PluginOutputDebug("%s %d %p SnapshotOpen:%d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen);
}
bool PluginLocalSetting::getSnapshotOpenFlag()
{
    PluginOutputDebug("%s %d %p SnapshotOpen:%d", __FUNCTION__, __LINE__, this, m_bSnapshotOpen);
    return m_bSnapshotOpen;
}