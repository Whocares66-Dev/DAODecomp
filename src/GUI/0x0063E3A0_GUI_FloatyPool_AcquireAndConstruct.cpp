#include <new>
#include "DebugWorldSpaceTextFloaty.h"  // verified class header (tools/adopt.py)



namespace GUI {

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    T* Acquire();
    T* AcquireAndConstruct();
};

// FUNCTION: 0x0063E3A0
template <>
DebugWorldSpaceTextFloaty* FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct()
{
    DebugWorldSpaceTextFloaty* p = Acquire();
    if (p != 0) {
        new (p) DebugWorldSpaceTextFloaty();
    }
    return p;
}

}
