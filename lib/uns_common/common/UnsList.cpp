#include "UnsList.h"
#include <memory.h>

#ifndef NULL
    #define NULL 0
#endif

void ZeroUnsListNode(UnsListNode* unsListNode, unsigned int size)
{
    memset(unsListNode, 0, sizeof(UnsListNode) * size);
}

void ZeroUnsList(UnsList* unsList)
{
    memset(unsList, 0, sizeof(UnsList));
}

void ArrayToUnsListNode(void* array, unsigned int cellSize, unsigned int size, UnsListNode* arrListNode)
{
    //ZeroUnsListNode(arrListNode, size);

    UnsListNode* pPrevNode = NULL;
    for (int i = 0; i < size; ++i)
    {
        void* pSrc = (char*)array + i * cellSize;
        UnsListNode* pNode = &arrListNode[i];

        pNode->pData = pSrc;
        pNode->prevNode = pPrevNode;
        pNode->nextNode = NULL;

        if (NULL != pPrevNode)
            pPrevNode->nextNode = pNode;

        pPrevNode = pNode;
    }
}

void InitUnsList(UnsList* unsList, UnsListNode* arrListNode, unsigned int size)
{
    //ZeroUnsList(unsList);
    unsList->headNode = &arrListNode[0];
    unsList->tailNode = &arrListNode[size - 1];
    unsList->nSize = size;
    unsList->nUsingNum = 0;
}

UnsListNode* OccupyUnsListNode(UnsList* unsList)
{
    if (unsList->nSize <= unsList->nUsingNum)
        return NULL;

    UnsListNode* pNode = unsList->tailNode;
    unsList->tailNode = pNode->prevNode;
    unsList->tailNode->nextNode = NULL;

    unsList->headNode->prevNode = pNode;

    pNode->prevNode = NULL;
    pNode->nextNode = unsList->headNode;

    unsList->headNode = pNode;
    unsList->nUsingNum++;
    return pNode;
}

void ReleaseUnsListNode(UnsList* unsList, UnsListNode* unsListNode)
{
    if (NULL != unsListNode->nextNode)
    {
        unsListNode->nextNode->prevNode = unsListNode->prevNode;
        if (unsList->headNode == unsListNode)
            unsList->headNode = unsListNode->nextNode;
    }

    if (NULL != unsListNode->prevNode)
    {
        unsListNode->prevNode->nextNode = unsListNode->nextNode;
        if (unsList->tailNode == unsListNode)
            unsList->tailNode = unsListNode->prevNode;
    }

    unsListNode->prevNode = unsList->tailNode;
    unsListNode->nextNode = NULL;
    unsList->tailNode->nextNode = unsListNode;
    unsList->tailNode = unsListNode;

    unsList->nUsingNum--;
}
