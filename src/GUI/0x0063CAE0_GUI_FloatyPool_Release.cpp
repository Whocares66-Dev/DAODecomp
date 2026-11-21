#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

class DebugWorldSpaceTextFloaty {
public:
    virtual ~DebugWorldSpaceTextFloaty();
};

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

namespace ECBase {
template<class T> struct ECDynArray : public Core::Core {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

namespace Multithreading {


class ScopedLock {
public:
    int pad[2];
    ScopedLock(Mutex* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace GUI {

template<class T>
class FloatyPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<T*> items;
    unsigned int count;
    Multithreading::Mutex mutex;

    void Release(void* floatyRef);
};

// FUNCTION: 0x0063CAE0
template<class T>
void FloatyPool<T>::Release(void* floatyRef)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = items.VectorIndexOf((unsigned int*)floatyRef);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    T** slot = (T**)floatyRef;
    (*slot)->~T();
    count = count - 1;
    *items.At(idx) = *items.At(count);
    *items.At(count) = *slot;
    *slot = 0;
}

template void FloatyPool<DebugWorldSpaceTextFloaty>::Release(void* floatyRef);

}
