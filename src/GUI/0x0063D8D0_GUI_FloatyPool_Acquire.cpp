#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

class ActionBarFloaty;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int header;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& operator[](unsigned int i);
    T* At(unsigned int index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return first + index;
        }
        return &s_default;
    }
};
}

namespace GUI {

template <class T>
class FloatyPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ActionBarFloaty*> items;
    unsigned int unk20;
    Multithreading::Mutex mutex;
    bool Grow(unsigned int n);
    void* Acquire();
};

// FUNCTION: 0x0063D8D0
template <class T>
void* FloatyPool<T>::Acquire()
{
    ActionBarFloaty* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = items.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = *items.At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = items[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void* FloatyPool<ActionBarFloaty>::Acquire();

}
