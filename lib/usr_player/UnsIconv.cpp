#include "UnsIconv.h"
#ifdef WIN32
#include "iconv.h"
#include <stdio.h>
#include <memory.h>
#include <string.h>

UnsIconv::UnsIconv(void)
{
}

UnsIconv::~UnsIconv(void)
{
}

char* UnsIconv::GB2312ToUTF8(const char* src, char* dst)
{
    IconvTranscoding("gb2312", src, "utf-8", dst);
    return dst;
}

char* UnsIconv::UTF8ToGB2312(const char* src, char* dst)
{
    IconvTranscoding("utf-8", src, "gb2312", dst);
    return dst;
}

void UnsIconv::IconvTranscoding(const char* encFrom, const char* src, const char* encTo, char* dst)
{
    printf("%s %s\n", encFrom, encTo);
    iconv_t cd = iconv_open(encTo, encFrom);
    if (cd == (iconv_t) - 1)
    {
        printf("%s %d %d\n", __FILE__, __LINE__, errno);
        return ;
        //throw SysIOException("iconv_open");
    }

    /* 存放转换后的字符串 */
    size_t outlen = 1024;
    char outbuf[1024];
    memset(outbuf, 0, outlen);

    /* 由于iconv()函数会修改指针，所以要保存源指针 */
    char buf[1024];
    strcpy(buf, src);

    const char* tempinbuf = buf;
    char* tempoutbuf = outbuf;

    size_t src_len = strlen(src);
    size_t ret = iconv(cd, &tempinbuf, &src_len, &tempoutbuf, &outlen);
    if (ret == -1)
    {
        printf("%s %d %d\n", __FILE__, __LINE__, errno);
        return ;
        //throw SysIOException("iconv");
    }

    strcpy(dst, outbuf);
    /* 关闭句柄 */
    iconv_close(cd);
}
#endif