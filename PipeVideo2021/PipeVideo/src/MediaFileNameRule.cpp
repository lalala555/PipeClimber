#include "MediaFileNameRule.h"

MediaFileNameRule::MediaFileNameRule()
{
}

MediaFileNameRule::~MediaFileNameRule()
{
}

string MediaFileNameRule::GenRecordName(Srod::PipeVideo::User& user, Srod::PipeVideo::PVConfig& config, Srod::PipeVideo::Title& title)
{
    return "";
    /*string dir = config.data_dir() + user.username() + "\\" + title.inspect_location() + "\\";
    string rule = config.video_file_name_rule();
    string value = RuleToValue(rule, title);
    string format = config.video_format();
    transform(format.begin(), format.end(), format.begin(), ::tolower);
    string file = value + "." + format;
    return dir + file;*/
}

string MediaFileNameRule::GenImageName(Srod::PipeVideo::User& user, Srod::PipeVideo::PVConfig& config, Srod::PipeVideo::Title& title)
{
    return "";
    /*string dir = config.data_dir() + user.username() + "\\" + title.inspect_location() + "\\";
    string rule = config.video_file_name_rule();
    string value = RuleToValue(rule, title);
    string file = value + ".jpg";
    return dir + file;*/
}

string MediaFileNameRule::RuleToValue(string rule, Srod::PipeVideo::Title& title)
{
    map<string, string> mapStr;
    mapStr["{task_name}"] = title.task_name();
    mapStr["{task_number}"] = title.task_number();
    mapStr["{inspect_location}"] = title.inspect_location();
    mapStr["{inspect_org}"] = title.inspect_org();
    mapStr["{inspector}"] = title.inspector();
    mapStr["{inspect_date}"] = title.inspect_date();
    mapStr["{inspect_direction}"] = title.inspect_direction();
    mapStr["{start_manhole_code}"] = title.start_manhole_code();
    mapStr["{end_manhole_code}"] = title.end_manhole_code();
    mapStr["{pipe_type}"] = title.pipe_type();
    mapStr["{pipe_matrial}"] = title.pipe_matrial();

    long long nowTs = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    tm* time = _localtime64(&nowTs);
    char buf[32] = { 0 };
    sprintf(buf, "%04d%02d%02d%02d%02d%02d", time->tm_year + 1900, time->tm_mon + 1, time->tm_mday, time->tm_hour, time->tm_min, time->tm_sec);
    mapStr["{ts}"] = buf;

    string value = rule;
    for (auto it = mapStr.begin(); it != mapStr.end(); it++)
    {
        int pos = -1;
        while ((pos = value.find(it->first)) != -1)
            value.replace(pos, it->first.length(), it->second);
    }
    return value;
}
