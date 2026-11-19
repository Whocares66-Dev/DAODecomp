// Candidate for 0x0063E1C0 GUI::FloatyPool<ActionBarFloaty>::AcquireAndConstruct.

#include <stddef.h>

__forceinline void* operator new(size_t, void* p) { return p; }
__forceinline void operator delete(void*, void*) {}

namespace GUI {

class ActionBarFloaty {
public:
    ActionBarFloaty();
};

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    T* Acquire();
    T* AcquireAndConstruct();
};

// FUNCTION: 0x0063E1C0
template <>
ActionBarFloaty* FloatyPool<ActionBarFloaty>::AcquireAndConstruct()
{
    ActionBarFloaty* p = Acquire();
    if (p != 0) {
        new (p) ActionBarFloaty();
    }
    return p;
}

}
