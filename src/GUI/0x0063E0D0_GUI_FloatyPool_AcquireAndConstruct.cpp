// Candidate for 0x0063E0D0 GUI::FloatyPool<IconFloaty>::AcquireAndConstruct.
#include <new>

namespace GUI {

class IconFloaty {
public:
    IconFloaty();
};

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    void* Acquire();
    void* AcquireAndConstruct();
};

// FUNCTION: 0x0063E0D0
template <>
void* FloatyPool<IconFloaty>::AcquireAndConstruct()
{
    IconFloaty* p = (IconFloaty*)Acquire();
    if (p != 0) {
        new (p) IconFloaty();
    }
    return p;
}

}
