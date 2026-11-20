#include <windows.h>

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
};

class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

class CCVisualEffect;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(T*)(unk4 + n * 4);
    }
    void* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    int pad0;
    int unk4;
    int unk8;
    static T s_default;
};
}

class CCVisualEffectPool {
public:
    int blocks[4];
    ECBase::ECDynArray<CCVisualEffect*> slots;
    int pad1C;
    unsigned int inUse;
    Multithreading::Mutex mutex;

    bool Grow(unsigned int n);
    CCVisualEffect* Acquire();
};

// FUNCTION: 0x0079E2B0
CCVisualEffect* CCVisualEffectPool::Acquire()
{
    CCVisualEffect* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = slots.size();
        unsigned int idx = inUse;
        if (idx < count) {
            inUse = idx + 1;
            result = *(CCVisualEffect**)slots.At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = inUse;
                inUse = idx + 1;
                result = *(CCVisualEffect**)slots.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
