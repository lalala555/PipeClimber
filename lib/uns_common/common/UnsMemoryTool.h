#ifndef _UNS_MEMORY_TOOL_H_
#define _UNS_MEMORY_TOOL_H_


template<class T>
void UnsMemCpy(const T& src, T& dst)
{
    if (&src == &dst)
        return ;

    memcpy(&dst, &src, sizeof(T));
}

template<class T>
bool UnsMemCmp(const T& src1, const T& src2)
{
    if (0 == memcmp(&src1, &src2, sizeof(T)))
        return true;

    return false;
}

void PrintMemory(const unsigned char* src, unsigned int len);

#endif //_UNS_MEMORY_TOOL_H_
