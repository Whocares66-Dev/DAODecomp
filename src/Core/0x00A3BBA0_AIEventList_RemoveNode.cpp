#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void* RemoveNode(void* a0);
};
// FUNCTION: 0x00A3BBA0
void* AIEventList::RemoveNode(void* a0)
{
    return p->RemoveNode(a0);
}
