#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

struct ScopedLock {
    int pad[2];
    ScopedLock(Mutex* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

struct Command {
    void FreeData();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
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
    int unkC;
    static T s_default;
};
}

struct Core {
    template<class T> int VectorIndexOf(T* value);
};

struct CommandPool {
    char pad0[0x10];
    ECBase::ECDynArray<Command*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
    void Release(unsigned int* param_1);
};

// FUNCTION: 0x0066DE30
void CommandPool::Release(unsigned int* param_1)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core*)&records)->VectorIndexOf(param_1);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= usedCount) {
        return;
    }
    ((Command*)*param_1)->FreeData();
    usedCount = usedCount - 1;
    *(Command**)records.At(idx) = *(Command**)records.At(usedCount);
    *(Command**)records.At(usedCount) = (Command*)*param_1;
    *param_1 = 0;
}
