#ifndef _UNS_LIST_H_
#define _UNS_LIST_H_

typedef struct UnsListNode UnsListNode;

typedef struct UnsListNode
{
    void*			pData;
    UnsListNode*	prevNode;
    UnsListNode*	nextNode;
} UnsListNode;

typedef struct UnsList
{
    UnsListNode*	headNode;
    UnsListNode*	tailNode;
    unsigned int	nSize;
    unsigned int	nUsingNum;
} UnsList;

void ZeroUnsListNode(UnsListNode* unsListNode, unsigned int size);
void ZeroUnsList(UnsList* unsList);
void ArrayToUnsListNode(void* array, unsigned int cellSize, unsigned int size, UnsListNode* arrListNode);
void InitUnsList(UnsList* unsList, UnsListNode* arrListNode, unsigned int size);

UnsListNode* OccupyUnsListNode(UnsList* unsList);
void ReleaseUnsListNode(UnsList* unsList, UnsListNode* unsListNode);

#endif //_UNS_LIST_H_