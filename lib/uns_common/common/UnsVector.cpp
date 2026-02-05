#include "UnsVector.h"
#include <memory.h>
#include <string.h>

void moveArraryIndex(void* arrary, unsigned short cellSize, unsigned short index, unsigned short& num)
{
    if (NULL == arrary || 0 == num || index >= num)
        return ;

    int nTailNum = num - 1 - index;
    if (nTailNum > 0)
    {
        void* pDst = (char*)arrary + index * cellSize;
        void* pSrc = (char*)arrary + (index + 1) * cellSize;
        unsigned int nDataLen = nTailNum * cellSize;
        memmove(pDst, pSrc, nDataLen);
    }
    num--;
}