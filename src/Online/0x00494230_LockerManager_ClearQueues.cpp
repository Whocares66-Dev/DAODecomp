#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    char unk0;
    Mutex* mutex;

    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace ECMemory {
void __cdecl Free(void* buffer);
}

void __cdecl _invalid_parameter_noinfo();

class OnlineRec68 {
public:
    void* data;
    char pad4[0x64];
};

class OnlineRec48 {
public:
    char pad0[0x48];
};

extern OnlineRec68 g_defaultLockerUploadRequest;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;

    void RemoveAt(unsigned int index);
    void Clear(bool freeMemory);

    __forceinline unsigned size()
    {
        unsigned count = 0;
        if (first)
            count = last - first;
        return count;
    }

    __forceinline T& get()
    {
        if (size()) {
            if (size() <= 0)
                _invalid_parameter_noinfo();
            return first[0];
        }
        return *(T*)&g_defaultLockerUploadRequest;
    }
};
}

class LockerManager {
public:
    char pad0[0x2904];
    ECBase::ECDynArray<OnlineRec68> list2904;
    ECBase::ECDynArray<OnlineRec48> list2914;
    char pad2924[0x40];
    Multithreading::Mutex mutex2964;
    Multithreading::Mutex mutex2984;
    ECBase::ECDynArray<unsigned int> list29a4;

    void ClearQueues();
};

// FUNCTION: 0x00494230
void LockerManager::ClearQueues()
{
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        while (list2904.size()) {
            if (list2904.get().data) {
                ECMemory::Free(list2904.get().data);
                list2904.get().data = 0;
            }
            list2904.RemoveAt(0);
        }
    }
    {
        Multithreading::ScopedLock lock(&mutex2984, true);
        list29a4.Clear(true);
    }
    while (list2914.size())
        list2914.RemoveAt(0);
}
