#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void* PopFront();
};
// FUNCTION: 0x0064A620
void* AIEventList::PopFront()
{
    return p->PopFront();
}
