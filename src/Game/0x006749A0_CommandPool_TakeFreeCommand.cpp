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

struct Command;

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

class CommandPool {
public:
    int pad0[4];
    ECBase::ECDynArray<Command*> records;
    int pad1;
    unsigned int usedCount;
    Multithreading::Mutex mutex;

    bool AddBlock(unsigned int count);
    void* TakeFreeCommand();
};

// FUNCTION: 0x006749A0
void* CommandPool::TakeFreeCommand()
{
    Command* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count) {
            usedCount = idx + 1;
            result = *(Command**)records.At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (AddBlock(count)) {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(Command**)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
