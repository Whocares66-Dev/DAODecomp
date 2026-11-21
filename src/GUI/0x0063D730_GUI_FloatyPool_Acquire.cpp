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

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GUI {
class IconFloaty;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& Elem(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* Get(unsigned int i) {
        if (i < size()) return &Elem(i);
        return &s_default;
    }
    T* operator[](unsigned int i);
};
}

namespace GUI {
template <class T>
class FloatyPool {
public:
    int pad0[4];
    ECBase::ECDynArray<IconFloaty*> items;
    unsigned int count;
    Multithreading::Mutex mutex;
    bool Grow(unsigned int n);
    void* Acquire();
};

// FUNCTION: 0x0063D730
template <class T>
void* FloatyPool<T>::Acquire()
{
    IconFloaty* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int n = items.size();
        unsigned int idx = count;
        if (idx < n) {
            count = idx + 1;
            result = *items.Get(idx);
        } else {
            if (n <= 1) n = 1;
            if (Grow(n)) {
                idx = count;
                count = idx + 1;
                result = *items[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void* FloatyPool<IconFloaty>::Acquire();
}
