#include <vector>
#include <algorithm>
#include "Multithreading/ScopedLock.h"

// best attempt, score 2 (0 = match), Claude Haiku 5.5: score 2 (2 bytes at +0xf4): only difference is `add edi,-4` in the original vs `sub edi,4` in ours, for the in-place `last - 1` before the second check (`last >= queue.last` invalid) in the loop. Matched: frame, EH, remove_if/erase/loop, time check. Levers found: `void** volatile seen = last;` gives the local store; `int n = queue.first==0 ? 0 : (int)((char*)last - (char*)first) >> 2; if (n != 0)` gives sar 2; `if (param_1) Lock(-1); else if (!Lock(0)) return;`. Tried last+=-1, last=last+(-1), --last, (char*)last+-4, (unsigned)last+0xfffffffc, separate back temp: all give sub or other registers. Suspect a different expression form for the decrement.
namespace Multithreading {
class ReferencedObject {
public:
    virtual ~ReferencedObject();
    virtual bool IsReferenced();
};


}

namespace Clock {
unsigned __int64 __cdecl Microseconds();
}

void __cdecl _invalid_parameter_noinfo();


namespace Multithreading {


class SynchSafeDeleteQueue {
public:
    std::vector<void*> queue;
    Mutex drainMutex;
    Mutex addMutex;
    unsigned char flag;

    static bool IsStillReferenced(ReferencedObject* obj);
    void DeleteUnreferenced(bool param_1);
};
}

namespace Multithreading {
struct RemovePair {
    void* a;
    void* b;
};
}


// FUNCTION: 0x004CADD0
void Multithreading::SynchSafeDeleteQueue::DeleteUnreferenced(bool param_1)
{
    ScopedLock lock(&drainMutex, false);
    if (param_1) {
        lock.Lock(-1);
    } else {
        if (!lock.Lock(0)) {
            return;
        }
    }
    unsigned __int64 start = Clock::Microseconds();
    queue.erase(std::remove_if(queue.begin(), queue.end(), (bool (*)(void*))IsStillReferenced), queue.end());
    while (!queue.empty()) {
        ReferencedObject* obj = (ReferencedObject*)queue.back();
        queue.pop_back();
        if (obj != 0 && obj->IsReferenced()) {
            delete obj;
        }
        if (!param_1) {
            unsigned __int64 now = Clock::Microseconds();
            if (now - start > 1000) {
                break;
            }
        }
    }
}

