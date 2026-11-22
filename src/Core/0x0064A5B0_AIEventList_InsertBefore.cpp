#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void* InsertBefore(void* a0, void* a1);
};
// FUNCTION: 0x0064A5B0
void* AIEventList::InsertBefore(void* a0, void* a1)
{
    return p->InsertBefore(a0, a1);
}
