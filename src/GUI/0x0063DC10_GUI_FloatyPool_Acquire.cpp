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

class DebugWorldSpaceTextFloaty;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    T& operator[](unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& Chk(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& Get(unsigned int i) {
        if (i < size()) return Chk(i);
        return s_default;
    }
};
}

namespace GUI {
template <class T>
class FloatyPool {
public:
    int pad0[4];
    ECBase::ECDynArray<T*> items;
    int pad1C;
    int count;
    Multithreading::Mutex mutex;
    bool Grow(unsigned int count);
    void* Acquire();
};

// FUNCTION: 0x0063DC10
template <class T>
void* FloatyPool<T>::Acquire()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int cap = items.size();
        unsigned int idx = (unsigned int)count;
        if (idx < cap) {
            count = (int)(idx + 1);
            result = items.Get(idx);
        } else {
            unsigned int n = (cap > 1) ? cap : 1;
            if (Grow(n)) {
                unsigned int idx2 = (unsigned int)count;
                count = (int)(idx2 + 1);
                result = items[idx2];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void* FloatyPool<DebugWorldSpaceTextFloaty>::Acquire();
}
