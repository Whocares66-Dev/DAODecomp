#include "../../include/SwapRemoveList.h"

extern unsigned int DAT_00c355f8;

void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad0[2];
};
}

// From src/Core/0x006AEC30_SwapRemoveList_Remove.cpp
// FUNCTION: 0x006AEC30
void SwapRemoveList::Remove(unsigned int* value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = list.VectorIndexOf(value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= count)
        return;
    --count;
    list[idx] = list[count];
    list[count] = *value;
    *value = 0;
}

// FUNCTION: 0x006AF390
void SwapRemoveList::Clear()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int* ref;
            if (i < list.size()) {
                ref = list.first + i;
            } else {
                ref = &DAT_00c355f8;
            }
            Remove(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}
