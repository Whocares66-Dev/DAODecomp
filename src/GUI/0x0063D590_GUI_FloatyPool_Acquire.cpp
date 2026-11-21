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

class MessageFloaty;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& operator[](unsigned int i);
    T* Get(unsigned int i) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return first + i;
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
    ECBase::ECDynArray<T*> items;
    unsigned int count;
    Multithreading::Mutex mutex;
    bool Grow(unsigned int n);
    T* Acquire();
};

// FUNCTION: 0x0063D590
template <class T>
T* FloatyPool<T>::Acquire()
{
    T* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int n = items.size();
        if (count < n) {
            unsigned int i = count;
            count = i + 1;
            result = *items.Get(i);
        } else {
            if (n <= 1) {
                n = 1;
            }
            if (Grow(n)) {
                unsigned int j = count;
                count = j + 1;
                result = items[j];
            }
        }
        lock.Unlock();
    }
    return result;
}

template MessageFloaty* FloatyPool<MessageFloaty>::Acquire();

}
