#include "PooledList.h"  // verified class header (tools/adopt.py)

class AIEventList {
public:
    PooledList* p;
    void* InsertAfter(void* a0, void* a1);
};
// FUNCTION: 0x0064A5A0
void* AIEventList::InsertAfter(void* a0, void* a1)
{
    return p->InsertAfter(a0, a1);
}
