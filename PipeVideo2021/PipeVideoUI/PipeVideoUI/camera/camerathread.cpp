#include "camerathread.h"
#include "SrodMediaApi.h"
#include "SrodPlayerApi.h"
#include "SrodCallback.h"
#include <QDebug>
#include "PBSerializer.h"
#include "SrodPipeVideoApi.h"
#include "SrodIpcApi.h"
#include <Qtmath>
#include <QDateTime>

std::string getValue(std::string input, char delimiter)
{
    size_t pos = input.find(delimiter);
    if (pos != std::string::npos && pos + 1 < input.length())
    {
        return input.substr(pos + 1);
    }
    return input; // 没有找到或者后面没有字符
}

QString GetValues(QString text)
{
    int index =  text.indexOf(":");
    QString right = text.right(text.size() - index - 1);
    return right;
}

void CALLBACK LiveCallbackFront(long long handle, int error, void* pUser)
{
    if(pUser != nullptr)
    {
        CameraThread* obj = (CameraThread*)pUser;
        obj->HandleLiveError();
    }
    return ;
}

void CALLBACK LiveCallbackRear(long long handle, int error, void* pUser)
{
    if(pUser != nullptr)
    {
        CameraThread* obj = (CameraThread*)pUser;
        obj->HandleLiveError();
    }
    return ;
}

void CALLBACK RecordCallback(int status, int error, long long timestamp, void* dwUser)
{
    //qDebug()<<"status *********** "<< status <<" ************ error " << error << "*** time " << timestamp;
    CameraThread* obj = (CameraThread*)dwUser;
    obj->RecordStatus(status, error, timestamp);
    return ;
}

CameraThread::CameraThread(int p_CameraType, long long p_Wid, std::string p_ip, std::string p_user, std::string p_pwd, SettingDialog* p_obj)
{
    m_CameraType = p_CameraType;
    m_Wid = p_Wid;
    m_IP = p_ip;
    m_User = p_user;
    m_Pwd = p_pwd;
    m_SettingObj = p_obj;
    m_RecordStatus = Srod::PipeVideo::RECORD_IDLE;
    m_CurrentReocrdTime = 0;
    m_PlayTimeout = nullptr;
    m_CurrDistance =  tr("计米距离: ") + "0";
    m_CurrSpeed = tr("速度: ") + "0";
    m_CurrZoom = tr("倍数: ") + "0";
    m_CurrSlope = tr("坡度: ") + "0";
    m_meter = 0;
    m_angle = 0;
    m_CurrentHeight= 0;
    m_Dbpath= "";
    m_ptztype = 1;
    if(m_CameraType == FRONT_CAMERA)
    {
        m_UpdateOsdTimer = new QTimer(this);
        m_UpdateOsdTimer->setInterval(500);
        connect(m_UpdateOsdTimer, &QTimer::timeout, this, &CameraThread::SlotUpdateOsd);
    }
    else
    {
        m_UpdateOsdTimer = nullptr;
    }

}

CameraThread::~CameraThread()
{
    if(m_PlayTimeout != nullptr)
    {
        m_PlayTimeout->stop();
        delete m_PlayTimeout;
        m_PlayTimeout = nullptr;
    }
}

void CameraThread::RecordStatus(int p_status, int p_error, long long p_time)
{
    m_CurrentReocrdTime = p_time;
    if(p_error != 0)
    {
        SigRecordStatus(p_status, p_error);
        return;
    }
    if(m_RecordStatus != p_status)
    {
        m_RecordStatus = p_status;
        SigRecordStatus(p_status, p_error);
    }
}

uint CameraThread::GetCurrentRecordTime()
{
    return m_CurrentReocrdTime;
}

void CameraThread::SlotInitVideo()
{
#if 0
    SROD_Player_Enable_Hardware_Acceleration(true);
    SROD_Media_SetGlobal(10, 5, 1, 5);
    //SROD_Player_SetStretch(m_PlayerID, 0);
    int type = 1;
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        type = 2;
    m_PlayerID = SROD_Player_Init(type, m_Wid);
    if(m_CameraType == FRONT_CAMERA)
    {
        SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackFront, this);
        SROD_Player_SetOSDWindow(m_PlayerID, 960, 540);
    }
    else
      SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackRear, this);
    m_MediaHandle = SROD_Media_init(m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
    //SD1050和SD1090分开处理
    if(m_SettingObj->GetPtzType() == "SD1050F")
    {
        m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
        m_SettingObj->m_SourceMedia = m_MediaHandle;
        SetOSD();
    }
    else
    {
        if(m_MediaHandle != 0)
        {
            //增加模拟设备时，设置镜像效果无
            if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
             {
                SROD_Media_SetVideoMirrorSource(3,m_MediaHandle);
             }
            m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
            m_SettingObj->m_SourceMedia = m_MediaHandle;
            SetOSD();
            if(m_UpdateOsdTimer != nullptr)
                m_UpdateOsdTimer->start();
            emit SigVideoOpenOK(m_CameraType, true);
        }
        else
        {
            m_PlayTimeout = new QTimer;
            m_PlayTimeout->setInterval(3000);
            connect(m_PlayTimeout, &QTimer::timeout, this, &CameraThread::SlotPlayTimeout);
            m_PlayTimeout->start();
        }
    }
#endif

    SROD_Player_Enable_Hardware_Acceleration(true);
    SROD_Media_SetGlobal(10, 5, 1, 5);
    //SROD_Player_SetStretch(m_PlayerID, 0);
    int p_ptztype = RTSP_SOURCE;
    if(m_SettingObj->GetPtzType() == "SD1050F")
        p_ptztype = HTTP_SOURCE;
    if(m_CameraType == REAR_CAMERA)
        p_ptztype = RTSP_SOURCE;

    int type = 1;
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    {
        type = 2;
        p_ptztype = QCAP_SOURCE;
    }

    m_PlayerID = SROD_Player_Init(type, m_Wid);

#if 0
    if(m_CameraType == FRONT_CAMERA)
    {
        SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackFront, this);
        SROD_Player_SetOSDWindow(m_PlayerID, 960, 540);
        emit SigToPlayer(m_PlayerID);
        m_MediaHandle = SROD_Media_init(HTTP_SOURCE,m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
        if(m_MediaHandle != 0)
        {
            m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
            m_SettingObj->m_SourceMedia = m_MediaHandle;
            SetOSD();
            emit SigVideoOpenOK(m_CameraType, true);
        }
        else
        {
           // m_ptztype = 2;
            m_PlayTimeout = new QTimer;
            m_PlayTimeout->setInterval(3000);
            connect(m_PlayTimeout, &QTimer::timeout, this, &CameraThread::SlotPlayTimeout);
            m_PlayTimeout->start();
        }

    }
    else
    {
        SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackRear, this);
        m_MediaHandle = SROD_Media_init(RTSP_SOURCE,m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
        if(m_MediaHandle != 0)
        {
            //增加模拟设备时，设置镜像效果无
            if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
            {
                SROD_Media_SetVideoMirrorSource(3,m_MediaHandle);
            }
            m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
            m_SettingObj->m_SourceMedia = m_MediaHandle;
            SetOSD();
            if(m_UpdateOsdTimer != nullptr)
                m_UpdateOsdTimer->start();
            emit SigVideoOpenOK(m_CameraType, true);
        }
        else
        {
            // m_ptztype = 1;
            m_PlayTimeout = new QTimer;
            m_PlayTimeout->setInterval(3000);
            connect(m_PlayTimeout, &QTimer::timeout, this, &CameraThread::SlotPlayTimeout);
            m_PlayTimeout->start();
        }

    }

#endif

    if(m_CameraType == FRONT_CAMERA)
    {
        SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackFront, this);
        SROD_Player_SetOSDWindow(m_PlayerID, 960, 540);
        emit SigToPlayer(m_PlayerID);
    }
    else
    {
        //500W延迟
       // PauseRear(true);
        m_SettingObj->m_RearMedia = m_PlayerID;
        SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallbackRear, this);
    }
    m_ptztype = p_ptztype;
    m_MediaHandle = SROD_Media_init(p_ptztype,m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);

    //SD1050和SD1090分开处理
    if(m_SettingObj->GetPtzType() == "SD1050F")
    {
        if(m_MediaHandle != 0)
        {
            m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
            m_SettingObj->m_SourceMedia = m_MediaHandle;
            SetOSD();
            if(m_UpdateOsdTimer != nullptr)
                m_UpdateOsdTimer->start();
            emit SigVideoOpenOK(m_CameraType, true);
        }
        else
        {
            m_PlayTimeout = new QTimer;
            m_PlayTimeout->setInterval(3000);
            connect(m_PlayTimeout, &QTimer::timeout, this, &CameraThread::SlotPlayTimeout);
            m_PlayTimeout->start();
        }

    }
    else
    {
        if(m_MediaHandle != 0)
        {
            //增加模拟设备时，设置镜像效果无
            if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
            {
                SROD_Media_SetVideoMirrorSource(3,m_MediaHandle);
            }
            m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
            m_SettingObj->m_SourceMedia = m_MediaHandle;
            SetOSD();
            if(m_UpdateOsdTimer != nullptr)
                m_UpdateOsdTimer->start();
            emit SigVideoOpenOK(m_CameraType, true);
        }
        else
        {
            m_PlayTimeout = new QTimer;
            m_PlayTimeout->setInterval(3000);
            connect(m_PlayTimeout, &QTimer::timeout, this, &CameraThread::SlotPlayTimeout);
            m_PlayTimeout->start();
        }
    }
}

void CameraThread::SlotRun()
{
     m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
}

void CameraThread::SlotUninitVideoF()
{
    UninitLiveVideo();
}

void CameraThread::SlotUninitVideoR()
{
    UninitLiveVideo();
}

void CameraThread::UninitLiveVideo()
{
    if(m_UpdateOsdTimer != nullptr)
        m_UpdateOsdTimer->stop();
//    if(m_MediaHandle > 0 && m_PlayerID > 0 && !QString::fromStdString(m_IP).contains("rtsp"))
//        SROD_Media_CloseStream(m_MediaHandle, m_PlayerID);
//    if(m_MediaHandle >0 && !QString::fromStdString(m_IP).contains("rtsp"))
//        SROD_Media_uninit(m_MediaHandle);
    if(m_MediaHandle > 0 && m_PlayerID > 0 )
        SROD_Media_CloseStream(m_MediaHandle, m_PlayerID);
    if(m_MediaHandle >0 )
        SROD_Media_uninit(m_MediaHandle);
    SROD_Player_Uninit(m_PlayerID);
}

void CameraThread::HandleLiveError()
{
    if(m_MediaHandle >0 )
        SROD_Media_uninit(m_MediaHandle);
    emit SigVideoOpenOK(m_CameraType, false);
    m_MediaHandle = SROD_Media_init(m_ptztype,m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
    //m_MediaHandle = SROD_Media_init(m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
    if(m_MediaHandle != 0)
    {
        m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
        SetOSD();
        emit SigVideoOpenOK(m_CameraType, true);
    }
}

void CameraThread::SetDeviceType(QString p_device)
{
    m_DeviceType = p_device;
}

void CameraThread::ClearHeight()
{
    m_CurrentHeight = 0.0;
}

void CameraThread::PauseRear(bool check)
{
    SROD_RearCamera_Show(m_PlayerID,check);
}

void CameraThread::SlotStopVideo()
{
    SROD_Media_CloseStream(m_MediaHandle, m_PlayerID);
}

void CameraThread::SlotSnapshot(const QString p_file, bool p_need)
{
    int ret = SROD_Player_Snapshot(m_PlayerID, p_file.toStdString().c_str());
    if(p_need)
        emit SigSnapshotStatus(ret);
}

void CameraThread::SlotPauseRecord(int p_state)
{
    SROD_Player_PauseRecord(m_PlayerID, p_state);
}

void CameraThread::SlotStartRecord(const QString p_language, const QString p_file,int width,int height)
{
    m_Language = p_language;
    if(SROD_Player_StartRecord(m_PlayerID, p_file.toStdString().c_str(),width,height, RecordCallback, this) == 0)
    {        
        QString dbName = p_file.split(".").at(0) + ".db";
        m_Dbpath = dbName;
        QString videoname = p_file.split("\\").last();
        int dbType = 1;
        if(p_language == "en")
            dbType = 2;
        int index = p_file.lastIndexOf("\\");
        QString titleDb = p_file.left(index);
        titleDb += "\\Crawler_title.db";
        m_Titlepath = titleDb;
        if(SROD_PV_InitDataService(dbType, dbName.toStdString().c_str()) == 0 && SROD_PV_InitTitleService(titleDb.toStdString().c_str()) == 0)
        {
            char buf[2048] = {0};
            char buf1[2048] = {0};
            auto map = m_OSD.mutable_osds();
            Srod::PipeVideo::Title taskInfo;
            taskInfo.set_videoname(videoname.toStdString());
            taskInfo.set_task_name((*map)["task_name"].text());
            taskInfo.set_task_number((*map)["task_number"].text());
            taskInfo.set_inspect_location((*map)["inspect_location"].text());
            taskInfo.set_inspect_org((*map)["inspect_org"].text());
            taskInfo.set_inspector((*map)["inspector"].text());
            taskInfo.set_inspect_date((*map)["inspect_date"].text());
            taskInfo.set_inspect_direction((*map)["inspect_direction"].text());
            taskInfo.set_start_manhole_code((*map)["start_manhole_code"].text());
            taskInfo.set_end_manhole_code((*map)["end_manhole_code"].text());
            taskInfo.set_manhole_start_depth(GetValues((*map)["manhole_start_depth"].text().c_str()).toFloat());
            taskInfo.set_pipe_type((*map)["pipe_type"].text());
            taskInfo.set_pipe_matrial((*map)["pipe_matrial"].text());
            taskInfo.set_pipe_diameter(GetValues((*map)["pipe_diameter"].text().c_str()).toInt());
            taskInfo.set_manhole_end_depth(0);
            taskInfo.set_pipe_length(GetValues((*map)["pipe_length"].text().c_str()).toDouble());

            taskInfo.set_longitude((*map)["longitude"].text());
            taskInfo.set_latitude((*map)["latitude"].text());
            taskInfo.set_altitude((*map)["altitude"].text());
            taskInfo.set_remark((*map)["remark"].text());


            //在新数据库里面写入
            QString currentTime = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
            m_RecordTime = currentTime;
            QString currentTime1 = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            Srod::PipeVideo::Title movieInfo;
            char t =':';
            movieInfo.set_id(currentTime.toStdString());
            std::string value = (*map)["inspect_date"].text();

            std::string inspect_date =  getValue(value,t);
            movieInfo.set_inspect_date(inspect_date);

            value =  (*map)["task_number"].text();
            std::string taskcode =  getValue(value,t);
            movieInfo.set_task_number(taskcode);

            value =  (*map)["task_name"].text();
            std::string task_name =  getValue(value,t);
            movieInfo.set_task_name(task_name);

            value =  (*map)["inspect_org"].text();
            std::string inspect_org =  getValue(value,t);
            movieInfo.set_inspect_org(inspect_org);
            value =  (*map)["inspector"].text();
            std::string inspector =  getValue(value,t);
            movieInfo.set_inspector(inspector);

            std::string devicetype =  "管道CCTV机器人";
            movieInfo.set_devicetype(devicetype);
            value =  (*map)["manhole_start_depth"].text();
            std::string manhole_start_depth =  getValue(value,t);
            movieInfo.set_manhole_start_depth(std::stoi(manhole_start_depth));

            value =  (*map)["start_manhole_code"].text();
            std::string start_manhole_code =  getValue(value,t);
            movieInfo.set_start_manhole_code(start_manhole_code);
            value =  (*map)["end_manhole_code"].text();
            std::string end_manhole_code =  getValue(value,t);
            movieInfo.set_end_manhole_code(end_manhole_code);
            value =  (*map)["inspect_location"].text();
            std::string inspect_location =  getValue(value,t);
            movieInfo.set_inspect_location(inspect_location);
            value =  (*map)["inspect_direction"].text();
            std::string inspect_direction =  getValue(value,t);
            movieInfo.set_inspect_direction(inspect_direction);
            value =  (*map)["pipe_type"].text();
            std::string pipe_type =  getValue(value,t);
            movieInfo.set_pipe_type(pipe_type);

            value =  (*map)["pipe_matrial"].text();
            std::string pipe_matrial =  getValue(value,t);
            movieInfo.set_pipe_matrial(pipe_matrial);


            value =  (*map)["pipe_diameter"].text();
            std::string pipe_diameter =  getValue(value,t);
            movieInfo.set_pipe_diameter(std::stoi(pipe_diameter));

            value =  (*map)["pipe_length"].text();
            std::string pipe_length =  getValue(value,t);
            movieInfo.set_pipe_length(std::stoi(pipe_length));

            movieInfo.set_videoname(videoname.toStdString());
            movieInfo.set_filepath(p_file.toStdString());
            movieInfo.set_createtime(currentTime1.toStdString());


            int len = taskInfo.ByteSizeLong();
            taskInfo.SerializeToArray(buf, 2048);
            int len1 = movieInfo.ByteSizeLong();
            movieInfo.SerializeToArray(buf1, 2048);
            SROD_PV_InsertTitle(dbName.toStdString().c_str(), buf, len);
            SROD_PV_InsertMovie(buf1,len1);


            SROD_PV_UninitDataService();
        }
    }
}

void CameraThread::SlotStopRecord(const QString p_language,const double length)
{
    SROD_Player_StopRecord(m_PlayerID, 0);
    int dbType = 1;
    if(p_language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0 && SROD_PV_InitTitleService(m_Titlepath.toStdString().c_str()) == 0)
    {
        SROD_PV_UpdateTitle(length);  
    }
     SROD_PV_UninitDataService();
}

void CameraThread::SlotUpdateOSD()
{
    m_OSD = m_SettingObj->GetCurrentOSD();
    AddOsdNewLine(&m_OSD);
    char buf[2048] = {0};
    int len = m_OSD.ByteSizeLong();
    m_OSD.SerializeToArray(buf, 2048);
    int nRet = SROD_Player_SetOSD(m_PlayerID, buf, len);
}

void CameraThread::SlotPlayTimeout()
{
    int p_ptztype = RTSP_SOURCE;
    if(m_SettingObj->GetPtzType() == "SD1050F")
        p_ptztype = HTTP_SOURCE;
    if(m_CameraType == REAR_CAMERA)
        p_ptztype = RTSP_SOURCE; 
    m_MediaHandle = SROD_Media_init(p_ptztype,m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
    //m_MediaHandle = SROD_Media_init(m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);

    if(m_MediaHandle != 0)
    {
        m_PlayTimeout->stop();
        m_PlayerRet = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
        SetOSD();
        if(m_UpdateOsdTimer != nullptr && !m_UpdateOsdTimer->isActive())
            m_UpdateOsdTimer->start();
        emit SigVideoOpenOK(m_CameraType, true);
    }
}

void CameraThread::SlotDistanceData(QString p_meter, QString p_speed, QString p_meterUnit, QString p_speedUnit)
{
    m_CurrDistance = tr("计米距离: ") + p_meter + p_meterUnit;
    m_CurrSpeed = tr("速度: ") + p_speed + p_speedUnit;

}

void CameraThread::SlotPoduData(double meter, int ang)
{
//角度转弧度
    double hudu = ang * (M_PI / 180);

    double unitvalue = 0;
    double newnumber = 0;
    if(m_meter == 0)
    {
        m_meter = meter;
        m_angle = ang;
    }
    else
    {
        unitvalue = meter - m_meter;
        m_meter = meter;
        m_CurrentHeight += sin(hudu) * unitvalue;
        QString number = QString::number(m_CurrentHeight,'f',2);
       newnumber  = number.toDouble() * 1000; //转为mm;
    }
    if(unitvalue  < 0.000001 && unitvalue > -0.000001)
        return;
//  m_Dbpath.replace("/", "\\");
   QByteArray array = m_Dbpath.toLocal8Bit();
   const  char * dbname = array.data();
//   int ret = SROD_PV_InitDataService(2,dbname);
 //   if(SROD_PV_InitDataService(2,dbname) == 0)
  //  {
 //   mutex.lock();
   int type = 1;
   if(m_Language == "en")
       type = 2;
   if(SROD_PV_InitDataService(type, m_Dbpath.toStdString().c_str()) == 0)
   {
       uint currTime = m_CurrentReocrdTime / 1000;
       QString time = GetStringTime(currTime);
       QStringList timelist = time.split(":");
          int time1 = 0;
       for(int i = 0; i < timelist.length(); i++)
       {
           time1 += timelist.at(i).toInt() * qPow(60, (2 - i));
       }

        SROD_PV_InsertSurPos(m_Dbpath.toStdString().c_str(),meter,newnumber,time1);
        SROD_PV_UninitDataService();
  }
   //    mutex.unlock();
}

void CameraThread::SlotPauseRear(bool check)
{
    SROD_RearCamera_Show(m_PlayerID,check);
}


void CameraThread::SlotZoomData(QString p_zoom)
{
    m_CurrZoom = tr("倍数: ") + p_zoom;
}

void CameraThread::SlotSlopeData(QString p_slope)
{
    m_CurrSlope = tr("坡度: ") + p_slope;
}

void CameraThread::SlotUpdateOsd()
{
    QString OsdTitle = "";
    QString OsdVal = "";
    OsdTitle += "distance";
    OsdVal += m_CurrDistance;
    OsdTitle += ",";
    OsdVal += ",";
    OsdTitle += "speed";
    OsdVal += m_CurrSpeed;
    OsdTitle += ",";
    OsdVal += ",";
    OsdTitle += "zoom";
    OsdVal += m_CurrZoom;
    OsdTitle += ",";
    OsdVal += ",";
    OsdTitle += "slope";
    OsdVal += m_CurrSlope;
    SROD_Player_ModifyOSD(m_PlayerID, Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO,
                       OsdTitle.toStdString().c_str(), OsdVal.toStdString().c_str());
}

void CameraThread::SetOSD()
{
    if(m_CameraType ==  FRONT_CAMERA)
    {
        m_OSD = m_SettingObj->GetCurrentOSD();
        AddOsdNewLine(&m_OSD);
        char buf[2048] = {0};
        int len = m_OSD.ByteSizeLong();
        m_OSD.SerializeToArray(buf, 2048);
        SROD_Player_SetOSD(m_PlayerID, buf, len);
    }
}

void CameraThread::AddOsdNewLine(Srod::PipeVideo::VideoOSD *m_OSD)
{
    auto map = m_OSD->mutable_osds();
    QString text = (*map)["task_name"].text().c_str();
    if(text.length() > 30)
    {
        text.insert(30, '\n');
        (*map)["task_name"].set_text(text.toStdString());
    }
    text = (*map)["task_number"].text().c_str();
    if(text.length() > 30)
    {
        text.insert(30, '\n');
        (*map)["task_number"].set_text(text.toStdString());
    }
    text = (*map)["inspect_location"].text().c_str();
    if(text.length() > 30)
    {
        text.insert(30, '\n');
        (*map)["inspect_location"].set_text(text.toStdString());
    }
    text = (*map)["inspect_org"].text().c_str();
    if(text.length() > 30)
    {
        text.insert(30, '\n');
        (*map)["inspect_org"].set_text(text.toStdString());
    }
    text = (*map)["remark"].text().c_str();
    int cnt = text.length() / 50;
    for(int i = 0; i < cnt; i++)
    {
        text.insert(51 * i + 50, '\n');
        (*map)["remark"].set_text(text.toStdString());
    }
}
