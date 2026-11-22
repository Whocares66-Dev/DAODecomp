#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void PushFront(void* a0);
};
// FUNCTION: 0x0064A580
void AIEventList::PushFront(void* a0)
{
    return p->PushFront(a0);
}
