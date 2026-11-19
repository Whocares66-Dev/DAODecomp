#include <new>

class Floaty {
public:
    char pad0[0x10];
};

class OffscreenIndicatorFloaty : public Floaty {
public:
    OffscreenIndicatorFloaty();
};

namespace GUI {
template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    T* Acquire();
    T* AcquireAndConstruct();
};

template class FloatyPool<OffscreenIndicatorFloaty>;
}

// FUNCTION: 0x0063E2B0
template <>
OffscreenIndicatorFloaty* GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct()
{
    OffscreenIndicatorFloaty* p = Acquire();
    if (p != 0) {
        new (p) OffscreenIndicatorFloaty();
    }
    return p;
}
