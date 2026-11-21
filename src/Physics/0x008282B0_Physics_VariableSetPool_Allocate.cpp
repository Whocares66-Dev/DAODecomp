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

namespace Physics {
template<class T> class PhysicsNxClothVariableSet;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* At(unsigned int index);
    T* Get(unsigned int i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace Physics {
template<class T>
class VariableSetPool {
public:
    typedef T* Elem;
    int pad0[4];
    ECBase::ECDynArray<Elem> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
    bool Grow(unsigned int count);
    void* Allocate();
};
}

// FUNCTION: 0x008282B0
template<class T>
void* Physics::VariableSetPool<T>::Allocate()
{
    Elem result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1)) {
        unsigned int count = unk10.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = *unk10.Get(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = *unk10.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

template class Physics::VariableSetPool<Physics::PhysicsNxClothVariableSet<float> >;
