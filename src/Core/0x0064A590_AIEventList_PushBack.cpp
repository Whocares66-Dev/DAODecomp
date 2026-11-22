#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void PushBack(void* a0);
};
// FUNCTION: 0x0064A590
void AIEventList::PushBack(void* a0)
{
    return p->PushBack(a0);
}
