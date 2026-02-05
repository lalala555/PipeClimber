#pragma once
#include "SrodPipeVideoDefine.pb.h"
#include <string>

using namespace std;

class MediaFileNameRule
{
public:
    MediaFileNameRule();
    ~MediaFileNameRule();
    static string GenRecordName(Srod::PipeVideo::User& user, Srod::PipeVideo::PVConfig& config, Srod::PipeVideo::Title& title);
    static string GenImageName(Srod::PipeVideo::User& user, Srod::PipeVideo::PVConfig& config, Srod::PipeVideo::Title& title);
private:
    static string RuleToValue(string rule, Srod::PipeVideo::Title& title);
};
