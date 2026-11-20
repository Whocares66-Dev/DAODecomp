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

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T* operator[](unsigned int index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return (T*)(unk4 + index * 4);
        }
        return &s_default;
    }
    int pad0;
    int unk4;
    int unk8;
    static T s_default;
};
}

template<int N>
class ChunkPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<unsigned int> records;
    int pad1C;
    int usedCount;
    Multithreading::Mutex mutex;

    bool Grow(unsigned int count);
    void* Acquire();
};

// FUNCTION: 0x006C3B90
template<int N>
void* ChunkPool<N>::Acquire()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count) {
            usedCount = idx + 1;
            result = *(void**)records[idx];
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(void**)records[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void* ChunkPool<160>::Acquire();
