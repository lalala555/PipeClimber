#include "DataService.h"
#include "SrodError.pb.h"
#include <fstream>

DataService::DataService()
{

}

int DataService::OpenDB(int p_type, const char* p_db)
{
    int ret = 0;
    try
    {
        m_db.open(p_db);
        if (p_type == 1)
            ret = CreateBugsTable();
        else if (p_type == 2)
        {
            ret = CreateBugsTable_en();
            ret = CreateTestTable();
        }

    }
    catch (CppSQLite3Exception &e)
    {
        const char* err = e.errorMessage();
        if (strstr(err, "already exists") != NULL)
            return Srod::Error::SROD_ERR_SUCCESS;
        else
            return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::OpenTitleDB(const char* p_titledb)
{
    int ret = 0;
    try
    {
        m_titledb.open(p_titledb);

        ret = CreateBugs();
        ret = CreateMovies();
        ret = CreateMovieTesting();
    }
    catch (CppSQLite3Exception &e)
    {
        const char* err = e.errorMessage();
        if (strstr(err, "already exists") != NULL)
            return Srod::Error::SROD_ERR_SUCCESS;
        else
            return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

void DataService::CloseDB()
{
    m_db.close();
    m_titledb.close();
}

int DataService::InsertBug(const Srod::PipeVideo::Bug p_bug)
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "INSERT INTO BUGS (VIDEONAME,IMAGENAME,BUGTYPE,BUGNAME,PIPENO,BUGLEVEL,BUGLENGTH,BUGLOCATION,BUGREMARK,BUGTIME,BUGCLOCK,UPDATETIME)" \
              "VALUES ('%s', '%s', '%s', '%s', '%s', %d, %f, %f, '%s', %d, %d, %lld)",
              p_bug.video_id().c_str(), p_bug.image_id().c_str(), p_bug.type().c_str(), p_bug.name().c_str(), p_bug.pipenumber().c_str(), p_bug.level(),
              p_bug.length(), p_bug.distance(), p_bug.remark().c_str(), p_bug.time_in_video(), p_bug.clock_description(), p_bug.updated_ts());
    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertBug_en(const Srod::PipeVideo::Bug p_bug)
{
    int ret = 0;
    char sql[2048] = { 0 };
    sprintf_s(sql, "INSERT INTO BUGS_EN (VIDEONAME,IMAGENAME,BUGTYPE,PIPENO,BUGLENGTH,BUGLOCATION,BUGREMARK,BUGTIME,BUGCLOCK,UPDATETIME," \
              "BUGPATH, BUGSTANDARD, BUGGROUPS, BUGCODE, BUGCODE_SIMPLE, SUBCODE, SUBCODE_SIMPLE, DISTANCE, VIDEOREF, MODIFIER," \
              "CONTINUOUS, BUGSIZE, FIRST, SECOND, PERCENT, JOINT, LOCATIONSTART, LOCATIONSTOP, REMARKS,CLOCK,CLOCK1,CLOCK2)" \
              "VALUES ('%s', '%s', '%s', '%s', %f, %f, '%s', %d, %d, %lld, '%s', '%s', '%s', '%s', '%s', '%s', '%s', %f, '%s', '%s', '%s', '%s', '%s', '%s', %d, '%s', '%s', '%s', '%s','%s', %d, %d)",
              p_bug.video_id().c_str(), p_bug.image_id().c_str(), p_bug.type().c_str(), p_bug.pipenumber().c_str(),
              p_bug.length(), p_bug.distance(), p_bug.remark().c_str(), p_bug.time_in_video(), p_bug.clock_description(), p_bug.updated_ts(),
              p_bug.image_path().c_str(), p_bug.bug_standard().c_str(), p_bug.bug_groups().c_str(), p_bug.bug_code().c_str(), p_bug.bug_codesimple().c_str(),
              p_bug.sub_code().c_str(), p_bug.sub_code_simple().c_str(), p_bug.distance_en(), p_bug.videoref().c_str(), p_bug.modifier().c_str(), p_bug.continuous().c_str(), p_bug.bug_size().c_str(),
              p_bug.bug_first().c_str(), p_bug.bug_second().c_str(), p_bug.bug_precent(), p_bug.joint().c_str(), p_bug.location_start().c_str(),
              p_bug.loaction_stop().c_str(), p_bug.remarks_en().c_str(), p_bug.clock().c_str(), p_bug.clock1(), p_bug.clock2());
    try
    {
        ret = m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

void databaseErrorCallback(void* pArg, int iErrCode, const char* zMsg)
{
    // log("./bb.log", " AAAA****************** (%d) %s\n", iErrCode, zMsg);
}

int DataService::InsertTitle(const char* p_db, const Srod::PipeVideo::Title &p_title)
{
    sqlite3_config(SQLITE_CONFIG_LOG, databaseErrorCallback);
    try
    {
        // m_db.open(p_db);
        CreateTitleTable();
    }
    catch (CppSQLite3Exception &e)
    {
        const char* err = e.errorMessage();
        if (std::string("SQLITE_ERROR[1]: table TASKS already exists") != err)
            return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    char sql[2048] = { 0 };
    sprintf_s(sql, "INSERT INTO TASKS (VIDEONAME,TASKNAME,TASKCODE,TESTLOCATION,TESTDATE,OWELLCODE,EWELLCODE,TESTDIRECTION,PIPETYPE,PIPEMATERIAL,PIPEDIAMETER,TEXTCOMPANY,INSPECTOR,AREA,SOIL,WELLDEPTH,WELLLENGTH,ALTITUDE,LONGITUDE,LATITUDE,REMARK)" \
              "VALUES ('%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s', %d, '%s', '%s', '%s', '%s', %f, %f, '%s', '%s', '%s', '%s')",
              p_title.videoname().c_str(), p_title.task_name().c_str(), p_title.task_number().c_str(), p_title.inspect_location().c_str(),
              p_title.inspect_date().c_str(), p_title.start_manhole_code().c_str(), p_title.end_manhole_code().c_str(),
              p_title.inspect_direction().c_str(), p_title.pipe_type().c_str(), p_title.pipe_matrial().c_str(), p_title.pipe_diameter(),
              p_title.inspect_org().c_str(), p_title.inspector().c_str(), p_title.district_importance().c_str(),
              p_title.soil_influence().c_str(), p_title.manhole_start_depth(), p_title.pipe_length(), p_title.altitude().c_str(),
              p_title.longitude().c_str(), p_title.latitude().c_str(), p_title.remark().c_str());
    try
    {
        int ret = m_db.execDML(sql);
        int bb = ret;
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        m_db.close();
        return Srod::Error::SROD_ERR_FAILED;
    }
    m_db.close();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertReport(const char* p_db, const char* imagepath)
{
    try
    {
        m_db.open(p_db);
        CreateReportTable();
    }
    catch (CppSQLite3Exception &e)
    {
        const char* err = e.errorMessage();
        if (std::string("SQLITE_ERROR[1]: table REPORT already exists") != err)
            return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    char sql[2048] = { 0 };
    sprintf_s(sql, "INSERT INTO REPORT (IMAGEPATH)" \
              "VALUES ('%s')",
              imagepath);
    try
    {
        int ret = m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        m_db.close();
        return Srod::Error::SROD_ERR_FAILED;
    }
    m_db.close();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryBug(const char* p_name, Srod::PipeVideo::Bug &p_bug)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS WHERE IMAGENAME GLOB '*%s*'", p_name);
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    p_bug.set_video_id(q.fieldValue(1));
    p_bug.set_image_id(q.fieldValue(2));
    p_bug.set_type(q.fieldValue(3));
    p_bug.set_name(q.fieldValue(4));
    p_bug.set_pipenumber(q.fieldValue(5));
    p_bug.set_level(q.getIntField(6));
    p_bug.set_length(q.getFloatField(7));
    p_bug.set_distance(q.getFloatField(8));
    p_bug.set_remark(q.fieldValue(9));
    p_bug.set_time_in_video(q.getIntField(10));
    p_bug.set_clock_description(q.getIntField(11));
    p_bug.set_updated_ts(q.getInt64Field(12));
    /*for (int fld = 0; fld < q.numFields(); fld++)
    {
        std::cout << q.fieldName(fld) << "(" << q.fieldDeclType(fld) << ")|";
        std::cout << "query2 :" << q.fieldIndex(q.fieldName(fld)) << std::endl;
    }
    std::cout << std::endl;
    std::cout << "query1 :" << q.numFields() << std::endl;
    while (!q.eof())
    {
        std::cout << q.fieldValue(0) << "|";
        std::cout << q.fieldValue(1) << "|" << std::endl;
        q.nextRow();
    }*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryBug_en(const char* p_name, Srod::PipeVideo::Bug & p_bug)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS_EN WHERE IMAGENAME GLOB '*%s*'", p_name);
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    p_bug.set_video_id(q.fieldValue(1));
    p_bug.set_image_id(q.fieldValue(2));
    p_bug.set_type(q.fieldValue(3));
    p_bug.set_image_path(q.fieldValue(4));
    p_bug.set_pipenumber(q.fieldValue(5));
    p_bug.set_bug_standard(q.fieldValue(6));
    p_bug.set_bug_groups(q.fieldValue(7));
    p_bug.set_bug_code(q.fieldValue(8));
    p_bug.set_bug_codesimple(q.fieldValue(9));
    p_bug.set_length(q.getFloatField(10));
    p_bug.set_distance(q.getFloatField(11));
    p_bug.set_remark(q.fieldValue(12));
    p_bug.set_time_in_video(q.getIntField(13));
    p_bug.set_clock_description(q.getIntField(14));
    p_bug.set_sub_code(q.fieldValue(15));
    p_bug.set_sub_code_simple(q.fieldValue(16));
    p_bug.set_distance_en(q.getFloatField(17));
    p_bug.set_videoref(q.fieldValue(18));
    p_bug.set_modifier(q.fieldValue(19));
    p_bug.set_continuous(q.fieldValue(20));
    p_bug.set_bug_size(q.fieldValue(21));
    p_bug.set_bug_first(q.fieldValue(22));
    p_bug.set_bug_second(q.fieldValue(23));
    p_bug.set_bug_precent(q.getIntField(24));
    p_bug.set_joint(q.fieldValue(25));
    p_bug.set_location_start(q.fieldValue(26));
    p_bug.set_loaction_stop(q.fieldValue(27));
    p_bug.set_remarks_en(q.fieldValue(28));
    p_bug.set_updated_ts(q.getInt64Field(29));
    p_bug.set_clock(q.fieldValue(30));
    p_bug.set_clock1(q.getInt64Field(31));
    p_bug.set_clock2(q.getInt64Field(32));
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::UpdateBug(const Srod::PipeVideo::Bug p_bug)
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "UPDATE BUGS SET PIPENO = '%s', BUGTIME = %d, BUGLOCATION = %f, BUGTYPE = '%s', BUGNAME = '%s', BUGLEVEL = %d, BUGLENGTH = %f," \
              "BUGREMARK = '%s', BUGCLOCK= %d, UPDATETIME = %lld WHERE IMAGENAME = '%s'",
              p_bug.pipenumber().c_str(), p_bug.time_in_video(), p_bug.distance(), p_bug.type().c_str(), p_bug.name().c_str(), p_bug.level(), p_bug.length(),
              p_bug.remark().c_str(), p_bug.clock_description(), p_bug.updated_ts(), p_bug.image_id().c_str());
    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::UpdateBug_en(const Srod::PipeVideo::Bug p_bug)
{
    char sql[2048] = { 0 };
    sprintf_s(sql, "UPDATE BUGS_EN SET PIPENO = '%s', BUGTYPE = '%s', BUGLENGTH = %f, BUGLOCATION = %f, BUGREMARK = '%s', BUGTIME = %d,"\
              "BUGCLOCK = %d, UPDATETIME = %lld, BUGPATH = '%s', BUGSTANDARD = '%s', BUGGROUPS = '%s', BUGCODE = '%s', BUGCODE_SIMPLE = '%s',"\
              "SUBCODE = '%s', SUBCODE_SIMPLE = '%s', DISTANCE = %f, VIDEOREF = '%s', MODIFIER = '%s', CONTINUOUS = '%s', BUGSIZE = '%s',"\
              "FIRST = '%s', SECOND = '%s', PERCENT = %d, JOINT = '%s', LOCATIONSTART = '%s', LOCATIONSTOP = '%s', REMARKS = '%s' , CLOCK = '%s',CLOCK1 = %d, CLOCK2 = %d WHERE IMAGENAME = '%s'",
              p_bug.pipenumber().c_str(), p_bug.type().c_str(), p_bug.length(), p_bug.distance(), p_bug.remark().c_str(), p_bug.time_in_video(), p_bug.clock_description(), p_bug.updated_ts(),
              p_bug.image_path().c_str(), p_bug.bug_standard().c_str(), p_bug.bug_groups().c_str(), p_bug.bug_code().c_str(), p_bug.bug_codesimple().c_str(),
              p_bug.sub_code().c_str(), p_bug.sub_code_simple().c_str(), p_bug.distance_en(), p_bug.videoref().c_str(), p_bug.modifier().c_str(), p_bug.continuous().c_str(),
              p_bug.bug_size().c_str(), p_bug.bug_first().c_str(), p_bug.bug_second().c_str(), p_bug.bug_precent(), p_bug.joint().c_str(), p_bug.location_start().c_str(),
              p_bug.loaction_stop().c_str(), p_bug.remarks_en().c_str(), p_bug.clock().c_str(), p_bug.clock1(), p_bug.clock2(), p_bug.image_id().c_str());

    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::DeleteBug(int p_type, const char* p_image)
{
    char sql[1024] = { 0 };
    if (p_type == 1)
        sprintf_s(sql, "DELETE FROM BUGS WHERE IMAGENAME GLOB '*%s*'", p_image);
    else if (p_type == 2)
        sprintf_s(sql, "DELETE FROM BUGS_EN WHERE IMAGENAME GLOB '*%s*'", p_image);
    else if (p_type == 3)
        sprintf_s(sql, "DELETE FROM BUGS_EN");
    else if (p_type == 4)
        sprintf_s(sql, "DELETE FROM TEST");
    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryAllBugs(const char* p_name, Srod::PipeVideo::BugList & p_bugs)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS WHERE VIDEONAME GLOB '*%s*'", p_name);
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    while (!q.eof())
    {
        Srod::PipeVideo::Bug* p_bug = p_bugs.add_bugs();
        p_bug->set_video_id(q.fieldValue(1));
        p_bug->set_image_id(q.fieldValue(2));
        p_bug->set_type(q.fieldValue(3));
        p_bug->set_name(q.fieldValue(4));
        p_bug->set_pipenumber(q.fieldValue(5));
        p_bug->set_level(q.getIntField(6));
        p_bug->set_length(q.getFloatField(7));
        p_bug->set_distance(q.getFloatField(8));
        p_bug->set_remark(q.fieldValue(9));
        p_bug->set_time_in_video(q.getIntField(10));
        p_bug->set_clock_description(q.getIntField(11));
        p_bug->set_updated_ts(q.getInt64Field(12));
        q.nextRow();
    }
    /*for (int fld = 0; fld < q.numFields(); fld++)
    {
        std::cout << q.fieldName(fld) << "(" << q.fieldDeclType(fld) << ")|";
        std::cout << "query2 :" << q.fieldIndex(q.fieldName(fld)) << std::endl;
    }
    std::cout << std::endl;
    std::cout << "query1 :" << q.numFields() << std::endl;
    while (!q.eof())
    {
        std::cout << q.fieldValue(0) << "|";
        std::cout << q.fieldValue(1) << "|" << std::endl;
        q.nextRow();
    }*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryAllBugs_en(const char* p_name, Srod::PipeVideo::BugList & p_bugs)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS_EN WHERE VIDEONAME GLOB '*%s*'", p_name);
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    while (!q.eof())
    {
        Srod::PipeVideo::Bug* p_bug = p_bugs.add_bugs();
        p_bug->set_video_id(q.fieldValue(1));
        p_bug->set_image_id(q.fieldValue(2));
        p_bug->set_type(q.fieldValue(3));
        p_bug->set_image_path(q.fieldValue(4));
        p_bug->set_pipenumber(q.fieldValue(5));
        p_bug->set_bug_standard(q.fieldValue(6));
        p_bug->set_bug_groups(q.fieldValue(7));
        p_bug->set_bug_code(q.fieldValue(8));
        p_bug->set_bug_codesimple(q.fieldValue(9));
        p_bug->set_length(q.getFloatField(10));
        p_bug->set_distance(q.getFloatField(11));
        p_bug->set_remark(q.fieldValue(12));
        p_bug->set_time_in_video(q.getIntField(13));
        p_bug->set_clock_description(q.getIntField(14));
        p_bug->set_sub_code(q.fieldValue(15));
        p_bug->set_sub_code_simple(q.fieldValue(16));
        p_bug->set_distance_en(q.getFloatField(17));
        p_bug->set_videoref(q.fieldValue(18));
        p_bug->set_modifier(q.fieldValue(19));
        p_bug->set_continuous(q.fieldValue(20));
        p_bug->set_bug_size(q.fieldValue(21));
        p_bug->set_bug_first(q.fieldValue(22));
        p_bug->set_bug_second(q.fieldValue(23));
        p_bug->set_bug_precent(q.getIntField(24));
        p_bug->set_joint(q.fieldValue(25));
        p_bug->set_location_start(q.fieldValue(26));
        p_bug->set_loaction_stop(q.fieldValue(27));
        p_bug->set_remarks_en(q.fieldValue(28));
        p_bug->set_updated_ts(q.getInt64Field(29));
        p_bug->set_clock(q.fieldValue(30));
        p_bug->set_clock1(q.getInt64Field(31));
        p_bug->set_clock2(q.getInt64Field(32));
        q.nextRow();
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryTitle(Srod::PipeVideo::Title & p_title)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM TASKS");
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    //p_title.set_id(q.fieldValue(1));
    p_title.set_videoname(q.fieldValue(1));
    p_title.set_task_name(q.fieldValue(2));
    p_title.set_task_number(q.fieldValue(3));
    p_title.set_inspect_location(q.fieldValue(4));
    p_title.set_inspect_date(q.fieldValue(5));
    p_title.set_start_manhole_code(q.fieldValue(6));
    p_title.set_end_manhole_code(q.fieldValue(7));
    p_title.set_inspect_direction(q.fieldValue(8));
    p_title.set_pipe_type(q.fieldValue(9));
    p_title.set_pipe_matrial(q.fieldValue(10));
    p_title.set_pipe_diameter(q.getFloatField(11));
    p_title.set_inspect_org(q.fieldValue(12));
    p_title.set_inspector(q.fieldValue(13));
    p_title.set_pipe_length(q.getFloatField(17));

    /*for (int fld = 0; fld < q.numFields(); fld++)
    {
    	std::cout << q.fieldName(fld) << "(" << q.fieldDeclType(fld) << ")|";
    	std::cout << "query2 :" << q.fieldIndex(q.fieldName(fld)) << std::endl;
    }
    std::cout << std::endl;
    std::cout << "query1 :" << q.numFields() << std::endl;
    while (!q.eof())
    {
    	std::cout << q.fieldValue(0) << "|";
    	std::cout << q.fieldValue(1) << "|" << std::endl;
    	q.nextRow();
    }*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::DeleteReport()
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "DELETE FROM REPORT WHERE REPORTID > 0");
    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertSurPos(const char* p_db, const double meter, const double height, const int time)
{
    try
    {
        // m_db.open(p_db);
        CreateSurposTable();
    }
    catch (CppSQLite3Exception &e)
    {
        const char* err = e.errorMessage();
        if (std::string("SQLITE_ERROR[1]: table SURPOS already exists") != err)
            return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    char sql[2048] = { 0 };

    sprintf_s(sql, "INSERT INTO SURPOS (METER,HEIGHT,POSTIME) VALUES ('%f', '%f','%d')", meter, height, time);
    try
    {
        int ret = m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        m_db.close();
        return Srod::Error::SROD_ERR_FAILED;
    }
    m_db.close();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryAllSurPos(Srod::PipeVideo::SlopeList & slopelist)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM SURPOS");
    try
    {
        q = m_db.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    while (!q.eof())
    {
        Srod::PipeVideo::Slope* p_slope = slopelist.add_slopes();
        p_slope->set_meter(q.getFloatField(1));
        p_slope->set_height(q.getFloatField(2));
        p_slope->set_postime(q.getIntField(3));
        q.nextRow();
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::UpdateTitle(double pipeLength)
{
    char sql[2048] = { 0 };
    sprintf_s(sql, "UPDATE TASKS SET WELLLENGTH = '%f'", pipeLength);

    try
    {
        m_db.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::OrderByAsc(Srod::PipeVideo::BugList & p_bugs)
{
    //先删测试表
    DeleteBug(4, "tt");
    //test加入
    char tt[2048] = { 0 };
    sprintf_s(tt, "INSERT INTO TEST SELECT * FROM BUGS_EN ORDER BY BUGLOCATION ASC");
    m_db.execDML(tt);
    //删掉
    DeleteBug(3, "tt");
    //重新添加
    char sql[2048] = { 0 };
    sprintf_s(sql, "INSERT INTO BUGS_EN SELECT * FROM TEST");
    m_db.execDML(sql);

    char ttt[2048] = { 0 };
    sprintf_s(ttt, "SELECT * FROM BUGS_EN ORDER BY BUGLOCATION ASC");


    CppSQLite3Query q;
    try
    {
        q = m_db.execQuery(ttt);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;

    //将排序后的数据插入

    while (!q.eof())
    {
        Srod::PipeVideo::Bug* p_bug = p_bugs.add_bugs();
        p_bug->set_video_id(q.fieldValue(1));
        p_bug->set_image_id(q.fieldValue(2));
        p_bug->set_type(q.fieldValue(3));
        p_bug->set_image_path(q.fieldValue(4));
        p_bug->set_pipenumber(q.fieldValue(5));
        p_bug->set_bug_standard(q.fieldValue(6));
        p_bug->set_bug_groups(q.fieldValue(7));
        p_bug->set_bug_code(q.fieldValue(8));
        p_bug->set_bug_codesimple(q.fieldValue(9));
        p_bug->set_length(q.getFloatField(10));
        p_bug->set_distance(q.getFloatField(11));
        p_bug->set_remark(q.fieldValue(12));
        p_bug->set_time_in_video(q.getIntField(13));
        p_bug->set_clock_description(q.getIntField(14));
        p_bug->set_sub_code(q.fieldValue(15));
        p_bug->set_sub_code_simple(q.fieldValue(16));
        p_bug->set_distance_en(q.getFloatField(17));
        p_bug->set_videoref(q.fieldValue(18));
        p_bug->set_modifier(q.fieldValue(19));
        p_bug->set_continuous(q.fieldValue(20));
        p_bug->set_bug_size(q.fieldValue(21));
        p_bug->set_bug_first(q.fieldValue(22));
        p_bug->set_bug_second(q.fieldValue(23));
        p_bug->set_bug_precent(q.getIntField(24));
        p_bug->set_joint(q.fieldValue(25));
        p_bug->set_location_start(q.fieldValue(26));
        p_bug->set_loaction_stop(q.fieldValue(27));
        p_bug->set_remarks_en(q.fieldValue(28));
        p_bug->set_updated_ts(q.getInt64Field(29));
        p_bug->set_clock(q.fieldValue(30));
        p_bug->set_clock1(q.getInt64Field(31));
        p_bug->set_clock2(q.getInt64Field(32));
        //InsertBug_en(*p_bug);
        q.nextRow();
    }

    //InsertBugs_en(p_bugs);
    return 0;
}

int DataService::InsertBugs_en(Srod::PipeVideo::BugList & p_bugs)
{
    for (int i = 0; i < p_bugs.bugs_size(); i++)
    {
        Srod::PipeVideo::Bug p_bug = p_bugs.bugs(i);
        int ret = 0;
        char sql[2048] = { 0 };
        sprintf_s(sql, "INSERT INTO BUGS_EN (VIDEONAME,IMAGENAME,BUGTYPE,PIPENO,BUGLENGTH,BUGLOCATION,BUGREMARK,BUGTIME,BUGCLOCK,UPDATETIME," \
                  "BUGPATH, BUGSTANDARD, BUGGROUPS, BUGCODE, BUGCODE_SIMPLE, SUBCODE, SUBCODE_SIMPLE, DISTANCE, VIDEOREF, MODIFIER," \
                  "CONTINUOUS, BUGSIZE, FIRST, SECOND, PERCENT, JOINT, LOCATIONSTART, LOCATIONSTOP, REMARKS,CLOCK,CLOCK1,CLOCK2)" \
                  "VALUES ('%s', '%s', '%s', '%s', %f, %f, '%s', %d, %d, %lld, '%s', '%s', '%s', '%s', '%s', '%s', '%s', %f, '%s', '%s', '%s', '%s', '%s', '%s', %d, '%s', '%s', '%s', '%s','%s', %d, %d)",
                  p_bug.video_id().c_str(), p_bug.image_id().c_str(), p_bug.type().c_str(), p_bug.pipenumber().c_str(),
                  p_bug.length(), p_bug.distance(), p_bug.remark().c_str(), p_bug.time_in_video(), p_bug.clock_description(), p_bug.updated_ts(),
                  p_bug.image_path().c_str(), p_bug.bug_standard().c_str(), p_bug.bug_groups().c_str(), p_bug.bug_code().c_str(), p_bug.bug_codesimple().c_str(),
                  p_bug.sub_code().c_str(), p_bug.sub_code_simple().c_str(), p_bug.distance_en(), p_bug.videoref().c_str(), p_bug.modifier().c_str(), p_bug.continuous().c_str(), p_bug.bug_size().c_str(),
                  p_bug.bug_first().c_str(), p_bug.bug_second().c_str(), p_bug.bug_precent(), p_bug.joint().c_str(), p_bug.location_start().c_str(),
                  p_bug.loaction_stop().c_str(), p_bug.remarks_en().c_str(), p_bug.clock().c_str(), p_bug.clock1(), p_bug.clock2());
        try
        {
            ret = m_db.execDML(sql);
        }
        catch (CppSQLite3Exception &e)
        {
            printf(" INSERT db failed ! %s\n", e.errorMessage());
            continue;
        }

    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertBugToCr(const Srod::PipeVideo::Bug &p_bug)
{

    std::string distance = std::to_string(p_bug.distance());
    std::string level = std::to_string(p_bug.level());
    std::string length = std::to_string(p_bug.length());
    std::string time_in_video = std::to_string(p_bug.time_in_video());
    int BugPos = p_bug.clock_description();
    int stopPos = BugPos % 100;
    int startPos = (BugPos - stopPos) / 100;
    char buffer1[10] = {0};
    char buffer2[10] = {0};
    sprintf(buffer1, "%02d", startPos);//转换123为"00123"
    sprintf(buffer2, "%02d", stopPos);//转换123为"00123"
    std::string dd(buffer1);
    std::string bb(buffer2);
    std::string clock_description = dd + bb;

    const char* aa = "0";
    // string clock = p_bug.clock1().c_str() + p_bug.clock2().c_str();
    //INSERT INTO "bugs" VALUES('20241109143225', '仙居县城区停车及基础设施提升改造工程（光明西路、仙中路、光明东路、后溪路、塔山沿路）-Y24—Y22_20241109143225.jpg', '/storage/emulated/0/PipeClimber/SLD/浙江省台州市仙居县', '仙居县城区停车及基础设施提升改造工程（光明西路、仙中路、光明东路、后溪路、塔山沿路）-Y24—Y22_20241109143223.mp4', 'Y24—Y22', 'Y24—Y22', '0', '', '2024-11-09', '', 0, '', 0.0, '', '0000', '_20241109143223', '', 1);
    char sql[2048] = { 0 };
    sprintf_s(sql, "INSERT INTO BUGS (BUGS_ID,FILENAME,FILEPATH,MPEGNAME,PIPECODE,GDCODE,DISTANCE,BUGTYPE,BTID,BUGNAME,BUGLEVEL,BUGDESCRIPT,BUGLENGTH,REMARKS,TIMESVIEW,MOVEID,DEFECTSSERIES,PLAYTIME)" \
              "VALUES ('%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s', '%s','%s', %d, '%s', %f, '%s','%s','%s','%s', %d)",
              p_bug.id().c_str(), p_bug.image_id().c_str(), p_bug.image_path().c_str(), p_bug.video_id().c_str(), p_bug.pipenumber().c_str(), p_bug.pipenumber().c_str(), distance.c_str(),
              p_bug.type().c_str(), p_bug.id().c_str(), p_bug.name().c_str(), p_bug.level(), p_bug.remark().c_str(), p_bug.length(), p_bug.remark().c_str(), clock_description.c_str(), p_bug.video_uid().c_str(), aa, p_bug.time_in_video());
    try
    {
        m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::UpdateBugToCr(const Srod::PipeVideo::Bug &p_bug)
{
    std::string distance = std::to_string(p_bug.distance());
    int BugPos = p_bug.clock_description();
    int stopPos = BugPos % 100;
    int startPos = (BugPos - stopPos) / 100;
    char buffer1[10] = { 0 };
    char buffer2[10] = { 0 };
    sprintf(buffer1, "%02d", startPos);//转换123为"00123"
    sprintf(buffer2, "%02d", stopPos);//转换123为"00123"
    std::string dd(buffer1);
    std::string bb(buffer2);
    std::string clock_description = dd + bb;

    char sql[2048] = { 0 };
    sprintf_s(sql, "UPDATE BUGS SET PIPECODE = '%s', GDCODE = '%s', DISTANCE = '%s', BUGTYPE = '%s', BUGNAME = '%s',BUGLEVEL = %d, BUGDESCRIPT = '%s',BUGLENGTH = %f," \
              "REMARKS = '%s', TIMESVIEW = '%s', PLAYTIME = %d WHERE FILENAME = '%s'",
              p_bug.pipenumber().c_str(), p_bug.pipenumber().c_str(), distance.c_str(), p_bug.type().c_str(), p_bug.name().c_str(), p_bug.level(),
              p_bug.remark().c_str(), p_bug.length(), p_bug.remark().c_str(), clock_description.c_str(), p_bug.time_in_video(), p_bug.image_id().c_str());
    try
    {
        m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::DeleteBugToCr(const char* p_image)
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "DELETE FROM BUGS WHERE FILENAME GLOB '*%s*'", p_image);
    try
    {
        m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" Delete db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}


int DataService::QueryBugToCr(const char* p_name,  Srod::PipeVideo::Bug &p_bug)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS WHERE FILENAME GLOB '*%s*'", p_name);
    try
    {
        q = m_titledb.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertMovie(const Srod::PipeVideo::Title & p_title)
{
    int ret = 0;
    char sql[4096] = { 0 };
    const char* aa = "0";

    sprintf_s(sql, "INSERT INTO MOVIES (MOVIES_ID,ROADNAME,PIPECODE,PIPETYPE,PIPECL,CREATEDATE,IMPORTDATE,FILENAME,TESTPLACE,OWELLCODE,EWELLCODE,MPEGNAME,READTIMES,MPEGPIPECODE,OWELLCHAR,OWELLNUM,BUGAMOUNT)" \
              "VALUES ('%s', '%s', '%s', '%s', '%s','%s','%s', '%s', '%s','%s','%s', '%s', '%s', '%s','%s','%s', '%s')",
              p_title.id().c_str(), aa, p_title.task_number().c_str(), p_title.pipe_type().c_str(), p_title.pipe_matrial().c_str(), p_title.createtime().c_str(), p_title.createtime().c_str(), p_title.filepath().c_str(),
              p_title.inspect_location().c_str(), p_title.start_manhole_code().c_str(), p_title.end_manhole_code().c_str(), p_title.videoname().c_str(), aa, aa, aa, aa, aa);
    try
    {
        int ret = m_titledb.execDML(sql);
        int bb = ret;
    }
    catch (CppSQLite3Exception &e)
    {
        const char* df = e.errorMessage();
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        //  m_titledb.close();
        return Srod::Error::SROD_ERR_FAILED;
    }
    //  m_titledb.close();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::InsertMovieTest(const Srod::PipeVideo::Title & p_title)
{
    int ret = 0;
    char sql[4096] = { 0 };
    const char* aa = "0";
    std::string PIPEGJ = std::to_string(p_title.pipe_diameter());
    std::string PIPELENGTH = std::to_string(p_title.pipe_length());
    std::string manhole_start_depth = std::to_string(p_title.manhole_start_depth());
    std::string pipecode = p_title.start_manhole_code() + "-" + p_title.end_manhole_code();
    /*sprintf_s(sql, "INSERT INTO MOVIES (MOVIES_ID,ROADNAME,PIPECODE,PIPETYPE,PIPECL,CREATEDATE,IMPORTDATE,FILENAME,TESTPLACE,OWELLCODE,EWELLCODE,MPEGNAME,READTIMES,MPEGPIPECODE,OWELLCHAR,OWELLNUM,BUGAMOUNT)" \
    	"VALUES ('%s', '%s', '%s', '%s', '%s','%s','%s', '%s', '%s','%s','%s', '%s', '%s', '%s','%s','%s', '%s')",
    	p_title.id().c_str(), aa, p_title.task_number().c_str(), p_title.pipe_type().c_str(), p_title.pipe_matrial().c_str(), p_title.createtime().c_str(), p_title.createtime().c_str(), p_title.filepath().c_str(),
    	p_title.inspect_location().c_str(), p_title.start_manhole_code().c_str(), p_title.end_manhole_code().c_str(), p_title.videoname().c_str(), aa, aa, aa, aa, aa);
    */  sprintf_s(sql, "INSERT INTO MOVIETESTING (MOVIES_ID,TESTDATE,TASKCODE,TASKNAME,TESTCOMP,INSPECTOR,DEVICETYPE,OWELLCODE,EWELLCODE,TESTPLACE," \
                  "TESTDIRECT, PIPETYPE, PIPECL, PIPEGJ, PIPELENGTH, MAPPOINT,WELLDEPTH, REMARKS, FILENAME, FILEPATH, PIPECODE,WELLDEPTHEND,OWELLCHAR,OWELLNUM,PLACEMAJOR,EARTHEFFECT,PICNUM,MTYPE)" \
                  "VALUES ('%s', '%s', '%s', '%s', '%s','%s', '%s', '%s','%s','%s', '%s', '%s', '%s', '%s','%s','%s','%s', '%s','%s','%s', '%s','%s','%s', '%s','%s','%s', '%s','%s')",
                  p_title.id().c_str(), p_title.inspect_date().c_str(), p_title.task_number().c_str(), p_title.task_name().c_str(),
                  p_title.inspect_org().c_str(), p_title.inspector().c_str(), p_title.devicetype().c_str(), p_title.start_manhole_code().c_str(), p_title.end_manhole_code().c_str(), p_title.inspect_location().c_str(),
                  p_title.inspect_direction().c_str(), p_title.pipe_type().c_str(), p_title.pipe_matrial().c_str(), PIPEGJ.c_str(), PIPELENGTH.c_str(), aa,
                  manhole_start_depth.c_str(), p_title.remark().c_str(), p_title.videoname().c_str(), p_title.filepath().c_str(), pipecode.c_str(), aa, aa, aa, aa, aa, aa, aa);
    try
    {
        ret = m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        const char* df = e.errorMessage();
        printf(" INSERT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::DeleteMovie(const char* p_image)
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "DELETE FROM MOVIES WHERE MPEGNAME GLOB '*%s*'", p_image);
    try
    {
        m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        std::string ss = e.errorMessage();
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::DeleteMovieTest(const char* p_image)
{
    char sql[1024] = { 0 };
    sprintf_s(sql, "DELETE FROM MOVIETESTING WHERE FILENAME GLOB '*%s*'", p_image);
    try
    {
        m_titledb.execDML(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        std::string ss = e.errorMessage();
        printf(" UPDATE db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DataService::QueryDbByJpg(const char* p_name,  Srod::PipeVideo::Bug &p_bug)
{
    char sql[1024] = { 0 };
    CppSQLite3Query q;
    sprintf_s(sql, "SELECT * FROM BUGS WHERE FILENAME GLOB '*%s*'", p_name);
    try
    {
        q = m_titledb.execQuery(sql);
    }
    catch (CppSQLite3Exception &e)
    {
        printf(" SELECT db failed ! %s\n", e.errorMessage());
        return Srod::Error::SROD_ERR_FAILED;
    }
    if (q.eof())
        return Srod::Error::SROD_ERR_NOT_FOUND;
    p_bug.set_video_id(q.fieldValue(3));
    return Srod::Error::SROD_ERR_SUCCESS;
}


int DataService::CreateBugsTable()
{
    std::string sql = "CREATE TABLE BUGS(" \
                      "BUGID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL," \
                      "VIDEONAME TEXT," \
                      "IMAGENAME TEXT," \
                      "BUGTYPE TEXT," \
                      "BUGNAME TEXT," \
                      "PIPENO TEXT," \
                      "BUGLEVEL INTEGER," \
                      "BUGLENGTH REAL," \
                      "BUGLOCATION REAL," \
                      "BUGREMARK TEXT," \
                      "BUGTIME INTEGER," \
                      "BUGCLOCK INTEGER," \
                      "UPDATETIME INTEGER);";
    return m_db.execDML(sql.c_str());
}

int DataService::CreateBugsTable_en()
{
    std::string sql = "CREATE TABLE BUGS_EN(" \
                      "BUGID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL," \
                      "VIDEONAME TEXT," \
                      "IMAGENAME TEXT," \
                      "BUGTYPE TEXT," \
                      "BUGPATH TEXT," \
                      "PIPENO TEXT," \
                      "BUGSTANDARD TEXT," \
                      "BUGGROUPS TEXT," \
                      "BUGCODE TEXT," \
                      "BUGCODE_SIMPLE TEXT," \
                      "BUGLENGTH REAL," \
                      "BUGLOCATION REAL," \
                      "BUGREMARK TEXT," \
                      "BUGTIME INTEGER," \
                      "BUGCLOCK INTEGER," \
                      "SUBCODE TEXT," \
                      "SUBCODE_SIMPLE TEXT," \
                      "DISTANCE REAL," \
                      "VIDEOREF TEXT," \
                      "MODIFIER TEXT," \
                      "CONTINUOUS TEXT," \
                      "BUGSIZE TEXT," \
                      "FIRST TEXT," \
                      "SECOND TEXT," \
                      "PERCENT INTEGER," \
                      "JOINT TEXT," \
                      "LOCATIONSTART TEXT," \
                      "LOCATIONSTOP TEXT," \
                      "REMARKS TEXT," \
                      "CLOCK TEXT," \
                      "CLOCK1 INTEGER," \
                      "CLOCK2 INTEGER," \
                      "UPDATETIME INTEGER);";
    return m_db.execDML(sql.c_str());
}

int DataService::CreateTitleTable()
{
    std::string sql = "CREATE TABLE TASKS(" \
                      "TASKID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL," \
                      "VIDEONAME TEXT," \
                      "TASKNAME TEXT," \
                      "TASKCODE TEXT," \
                      "TESTLOCATION TEXT," \
                      "TESTDATE TEXT," \
                      "OWELLCODE TEXT," \
                      "EWELLCODE TEXT," \
                      "TESTDIRECTION TEXT," \
                      "PIPETYPE TEXT," \
                      "PIPEMATERIAL TEXT," \
                      "PIPEDIAMETER INTEGER," \
                      "TEXTCOMPANY TEXT," \
                      "INSPECTOR TEXT," \
                      "AREA TEXT," \
                      "SOIL TEXT," \
                      "WELLDEPTH REAL," \
                      "WELLLENGTH REAL," \
                      "ALTITUDE TEXT," \
                      "LONGITUDE TEXT," \
                      "LATITUDE TEXT," \
                      "REMARK TEXT);";
    m_db.execDML(sql.c_str());
    return 0;
}

int DataService::CreateReportTable()
{
    std::string sql = "CREATE TABLE REPORT(" \
                      "REPORTID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL," \
                      "IMAGEPATH TEXT);";
    m_db.execDML(sql.c_str());
    return 0;
}

int DataService::CreateSurposTable()
{
    std::string sql = "CREATE TABLE SURPOS(" \
                      "SURPOSID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL," \
                      "METER INTEGER,"\
                      "HEIGHT INTEGER,"\
                      "POSTIME INTEGER);";
    m_db.execDML(sql.c_str());
    return 0;
}

int DataService::CreateTestTable()
{
    std::string sql = "CREATE TABLE TEST AS SELECT * FROM BUGS_EN";
    m_db.execDML(sql.c_str());
    return 0;
}

int DataService::CreateBugs()
{
    std::string sql = "CREATE TABLE BUGS(" \
                      "BUGS_ID TEXT PRIMARY KEY  NOT NULL," \
                      "FILENAME TEXT NOT NULL," \
                      "FILEPATH TEXT NOT NULL," \
                      "MPEGNAME TEXT NOT NULL," \
                      "PIPECODE TEXT NOT NULL," \
                      "GDCODE TEXT NOT NULL," \
                      "DISTANCE TEXT NOT NULL," \
                      "BUGTYPE TEXT NOT NULL," \
                      "BTID TEXT NOT NULL," \
                      "BUGNAME TEXT NOT NULL," \
                      "BUGLEVEL INTEGER NOT NULL," \
                      "BUGDESCRIPT TEXT NOT NULL," \
                      "BUGLENGTH REAL NOT NULL," \
                      "REMARKS TEXT NOT NULL," \
                      "TIMESVIEW TEXT NOT NULL," \
                      "MOVEID TEXT NOT NULL," \
                      "DEFECTSSERIES TEXT NOT NULL," \
                      "playTime INTEGER NOT NULL);";

    m_titledb.execDML(sql.c_str());
    return 0;
}


int DataService::CreateMovies()
{
    std::string sql = "CREATE TABLE movies(" \
                      "MOVIES_ID TEXT PRIMARY KEY  NOT NULL," \
                      "ROADNAME TEXT NOT NULL," \
                      "PIPECODE TEXT NOT NULL," \
                      "PIPETYPE TEXT NOT NULL," \
                      "PIPECL TEXT NOT NULL," \
                      "CREATEDATE TEXT NOT NULL," \
                      "IMPORTDATE TEXT NOT NULL," \
                      "FILENAME TEXT NOT NULL," \
                      "TESTPLACE TEXT NOT NULL," \
                      "OWELLCODE TEXT NOT NULL," \
                      "EWELLCODE TEXT NOT NULL," \
                      "MPEGNAME TEXT NOT NULL," \
                      "READTIMES TEXT NOT NULL," \
                      "MPEGPIPECODE TEXT NOT NULL," \
                      "OWELLCHAR TEXT NOT NULL," \
                      "OWELLNUM TEXT NOT NULL," \
                      "BUGAMOUNT TEXT NOT NULL);";

    m_titledb.execDML(sql.c_str());
    return 0;
}

int DataService::CreateMovieTesting()
{

    std::string sql = "CREATE TABLE MOVIETESTING(" \
                      "MOVIES_ID TEXT PRIMARY KEY  NOT NULL," \
                      "TESTDATE TEXT NOT NULL," \
                      "TASKCODE TEXT NOT NULL," \
                      "TASKNAME TEXT NOT NULL," \
                      "TESTCOMP TEXT NOT NULL," \
                      "INSPECTOR TEXT NOT NULL," \
                      "DEVICETYPE TEXT NOT NULL," \
                      "OWELLCODE TEXT NOT NULL," \
                      "EWELLCODE TEXT NOT NULL," \
                      "TESTPLACE TEXT NOT NULL," \
                      "TESTDIRECT TEXT NOT NULL," \
                      "PIPETYPE TEXT NOT NULL," \
                      "PIPECL TEXT NOT NULL," \
                      "PIPEGJ TEXT NOT NULL," \
                      "PIPELENGTH TEXT NOT NULL," \
                      "MAPPOINT TEXT NOT NULL," \
                      "WELLDEPTH TEXT NOT NULL," \
                      "REMARKS TEXT NOT NULL," \
                      "FILENAME TEXT NOT NULL," \
                      "FILEPATH TEXT NOT NULL," \
                      "PIPECODE TEXT NOT NULL," \
                      "WELLDEPTHEND TEXT NOT NULL," \
                      "OWELLCHAR TEXT NOT NULL," \
                      "OWELLNUM TEXT NOT NULL," \
                      "PLACEMAJOR TEXT NOT NULL," \
                      "EARTHEFFECT TEXT NOT NULL," \
                      "PICNUM TEXT NOT NULL," \
                      "MTYPE TEXT NOT NULL);";

    m_titledb.execDML(sql.c_str());
    return 0;
}
