#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class SubAction {
public:
    void FreeData();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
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

struct Core {
    template<class T> int VectorIndexOf(T* value);
};

class SubActionPool {
public:
    int blocks[4];
    ECBase::ECDynArray<SubAction*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
    void Release(unsigned int* record);
};

// FUNCTION: 0x0073C810
void SubActionPool::Release(unsigned int* record)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core*)&records)->VectorIndexOf(record);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= usedCount) {
        return;
    }
    ((SubAction*)*record)->FreeData();
    usedCount = usedCount - 1;
    *(SubAction**)records.GetAt(idx) = *(SubAction**)records.GetAt(usedCount);
    *(SubAction**)records.GetAt(usedCount) = (SubAction*)*record;
    *record = 0;
}
