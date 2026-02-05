#ifndef _UNS_SYSTEM_TOOL_H_
#define _UNS_SYSTEM_TOOL_H_

#if !defined(_WIN32)
    int checkexit(char* pfile);
    bool IsRunning(const char* applications);
    void UnsSystem(const char* cmd, char* cmdResult, int len);
    ushort crc16(unsigned char* buffer, ushort buffer_length);
    unsigned char AsciiToHex(unsigned char ascii);
    unsigned char crc(unsigned char* buffer, ushort buffer_length);
#endif

#endif //_UNS_SYSTEM_TOOL_H_
