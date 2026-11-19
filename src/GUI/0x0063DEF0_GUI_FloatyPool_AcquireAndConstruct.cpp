#include <new>

namespace GUI {

class StatsFloaty {
public:
    StatsFloaty();
};

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    T* Acquire();
    T* AcquireAndConstruct();
};

// FUNCTION: 0x0063DEF0
template <class T>
T* FloatyPool<T>::AcquireAndConstruct()
{
    T* p = Acquire();
    if (p != 0) {
        new (p) T();
    }
    return p;
}

template class FloatyPool<StatsFloaty>;

}
