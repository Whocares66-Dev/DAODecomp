#include <new>
#include "MessageFloaty.h"  // verified class header (tools/adopt.py)



namespace GUI {

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    T* Acquire();
    T* AcquireAndConstruct();
};

// FUNCTION: 0x0063DFE0
template <>
MessageFloaty* FloatyPool<MessageFloaty>::AcquireAndConstruct()
{
    MessageFloaty* p = Acquire();
    if (p != 0) {
        new (p) MessageFloaty();
    }
    return p;
}

}
