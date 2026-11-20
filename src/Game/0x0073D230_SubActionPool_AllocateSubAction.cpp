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

class SubAction;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)((last - first)); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    void* GetAt(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

class SubActionPool {
public:
    int blocks[4];
    ECBase::ECDynArray<SubAction*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;

    unsigned char Grow(unsigned int count);
    void* AllocateSubAction();
};

// FUNCTION: 0x0073D230
void* SubActionPool::AllocateSubAction()
{
    SubAction* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count) {
            usedCount = idx + 1;
            result = *(SubAction**)records.GetAt(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(SubAction**)records.GetAt(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
