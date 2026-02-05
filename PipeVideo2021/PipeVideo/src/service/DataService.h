#pragma once
#include "sqlite3.h"
#include "CppSqlite3.h"
#include <string>
#include "SrodPipeVideoDefine.pb.h"

//using namespace ormpp;
using namespace std;

class DataService
{
public:
    DataService();

    int OpenDB(int p_type, const char* p_db);
    int OpenTitleDB(const char* p_titledb);
    void CloseDB();
    int InsertBug(const Srod::PipeVideo::Bug p_bug);
    int InsertBug_en(const Srod::PipeVideo::Bug p_bug);
    int InsertTitle(const char* p_db, const Srod::PipeVideo::Title &p_title);
    int InsertReport(const char* p_db, const char* imagepath);
    int QueryBug(const char* p_name, Srod::PipeVideo::Bug &p_bug);
    int QueryBug_en(const char* p_name, Srod::PipeVideo::Bug &p_bug);
    int UpdateBug(const Srod::PipeVideo::Bug p_bug);
    int UpdateBug_en(const Srod::PipeVideo::Bug p_bug);
    int DeleteBug(int p_type, const char* p_image);
    int QueryAllBugs(const char* p_name, Srod::PipeVideo::BugList &p_bugs);
    int QueryAllBugs_en(const char* p_name, Srod::PipeVideo::BugList &p_bugs);
    int QueryTitle(Srod::PipeVideo::Title &p_title);
    int DeleteReport();
    int InsertSurPos(const char* p_db, const double meter, const double height, const int time);
    int QueryAllSurPos(Srod::PipeVideo::SlopeList & slopelist);
    int UpdateTitle(double pipeLength);

    int OrderByAsc(Srod::PipeVideo::BugList & p_bugs);

    int InsertBugs_en( Srod::PipeVideo::BugList & p_bugs);

    //添加bugs
    int InsertBugToCr(const Srod::PipeVideo::Bug &p_bug);
    //修改
    int UpdateBugToCr(const Srod::PipeVideo::Bug &p_bug);
    //删除
    int DeleteBugToCr(const char* p_image);
    //查询
    int QueryBugToCr(const char* p_name, Srod::PipeVideo::Bug &p_bug);
    //添加movie
    int InsertMovie(const Srod::PipeVideo::Title &p_title);
    //添加movietest
    int InsertMovieTest(const Srod::PipeVideo::Title &p_title);

    //删除movie
    int DeleteMovie(const char* p_image);
    //删除movietest
    int DeleteMovieTest(const char* p_image);

    int QueryDbByJpg(const char* p_name,  Srod::PipeVideo::Bug &p_bug);


private:
    int CreateBugsTable();
    int CreateBugsTable_en();
    int CreateTitleTable();
    int CreateReportTable();
    //调查点表
    int CreateSurposTable();
    //创建测试表
    int CreateTestTable();

    //创建bugs表（总表）
    int CreateBugs();
    //创建movies表
    int CreateMovies();
    //创建movietesting表
    int CreateMovieTesting();

private:
    CppSQLite3DB m_db;
    CppSQLite3DB m_titledb;
    list<pair<double, double>> surposes;


};