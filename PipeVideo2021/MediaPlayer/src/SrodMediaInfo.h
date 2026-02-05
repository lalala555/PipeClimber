#pragma once

static class SrodMediaInfo
{
public:

    static int GetMediaDuration(const char* p_file, long long* p_duration, unsigned char* p_data);

    static int GetSize(const char* p_file, int & width, int & height);

private:

};
