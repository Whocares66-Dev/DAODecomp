#include "../../include/CNetLayerIdQueue.h"

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    this->tag = tag;
}

// FUNCTION: 0x00A42010
unsigned short CNetLayerIdQueue::PopFront()
{
    if (!ids.empty()) {
        unsigned short result = ids.front();
        ids.pop_front();
        return result;
    }
    return tag;
}
