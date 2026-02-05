#ifndef _UNSICONV_H_
#define _UNSICONV_H_

#ifdef WIN32

class UnsIconv
{
public:
	UnsIconv(void);
	virtual ~UnsIconv(void);

    static char* GB2312ToUTF8(const char* src, char* dst);
    static char* UTF8ToGB2312(const char* src, char* dst);

private:
    static void IconvTranscoding(const char* encFrom, const char* src, const char* encTo, char* dst);
};

#endif

#endif //_UNSICONV_H_
