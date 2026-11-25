#include "GUI/FloatyPool.h"
#include <new>

namespace GUI {

class StatsFloaty {
public:
    StatsFloaty();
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
