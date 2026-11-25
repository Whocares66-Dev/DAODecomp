#include "DADM.h"

// FUNCTION: 0x004A83F0
bool DADM::AddOfferRequest(void* s1, void* s2, void* s3, void* s4, bool flag)
{
    AddMessageEntry(-1, s1, s2, s3, flag ? 3 : 1);
    return QueueDownloadRequest(s1, s2, s3, s4, flag);
}
