#include <new>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "MessageFloaty.h"  // verified class header (tools/adopt.py)

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Multithreading {

}



namespace GUI {

template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int param_1);
    bool Grow(unsigned int n);
    std::vector<T*> items;
    std::vector<T*> freeList;
    int count;
    Multithreading::Mutex lock;
};

// FUNCTION: 0x0063DF50
template <>
FloatyPool<MessageFloaty>::FloatyPool(unsigned int param_1)
    : items(0), freeList(0), count(0), lock(false, 0)
{
    if (param_1 > 0) {
        Grow(param_1);
    }
}

}
