// Candidate for 0x0063E310 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "DebugWorldSpaceTextFloaty.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}



namespace GUI {

template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int initial);
    bool Grow(unsigned int n);
    std::vector<T> items;
    std::vector<T> freeList;
    int count;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0063E310
template <class T>
FloatyPool<T>::FloatyPool(unsigned int initial)
    : items(0), freeList(0), count(0), mutex(false, 0)
{
    if (initial > 0) {
        Grow(initial);
    }
}

template class FloatyPool<DebugWorldSpaceTextFloaty>;

}
