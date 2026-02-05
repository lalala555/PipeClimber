#include "MediaConsumerIDMgr.h"
#include <memory.h>


MediaConsumerIDMgr::MediaConsumerIDMgr(void)
{
    memset(sConsumerID, 0, MAX_CONSUMER_ID);
}

MediaConsumerIDMgr::~MediaConsumerIDMgr(void)
{
}

MediaConsumerIDMgr* MediaConsumerIDMgr::GetInstance()
{
    static MediaConsumerIDMgr tcMgr;
    return &tcMgr;
}

int MediaConsumerIDMgr::ApplyConsumerID()
{
    LOCK_UNSMUTEX(mutex);
    int nConsumerID = 0;
    for (int i = 0; i < MAX_CONSUMER_ID; ++i)
    {
        if (0 != sConsumerID[i])
            continue;

        sConsumerID[i] = 1;
        nConsumerID = i + 1;
        break;
    }

    return nConsumerID;
}
void MediaConsumerIDMgr::RecoverConsumerID(const int p_nConsumerID)
{
    if (p_nConsumerID <= 0 || p_nConsumerID > MAX_CONSUMER_ID)
        return ;

    LOCK_UNSMUTEX(mutex);
    sConsumerID[p_nConsumerID - 1] = 0;
}

