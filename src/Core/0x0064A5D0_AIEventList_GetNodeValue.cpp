#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void* GetNodeValue(void* a0);
};
// FUNCTION: 0x0064A5D0
void* AIEventList::GetNodeValue(void* a0)
{
    return p->GetNodeValue(a0);
}
