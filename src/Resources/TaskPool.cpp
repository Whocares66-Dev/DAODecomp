#include "../../include/ECResMan/TaskPool.h"
// Isolate the dependency name already declared by the consolidated TaskPool header.
#define Mutex ScopedLockMutex
#define _interlockedbittestandset taskpool_windows_bittestandset
#define _interlockedbittestandreset taskpool_windows_bittestandreset
#include "Multithreading/ScopedLock.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef Mutex

class TaskObj {
public:
    virtual void Free(int flags);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

struct Core {
    template<class T> int VectorIndexOf(T* value);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first; T* last; T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* At(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }
};
}
namespace ECMemory {
void __cdecl operator_delete(void* p);
}

void* __cdecl operator_new(unsigned int size);

namespace Multithreading {
class Task { public: Task(int); };
}

namespace ECResMan {
struct Slot {
    ReadRequestTask* volatile p;
};
}

namespace ECResMan {
struct TaskGuard {
    ReadRequestTask* q;
    TaskGuard(ReadRequestTask* x) { *(ReadRequestTask* volatile*)&q = x; }
    ~TaskGuard() { q = 0; }
};
}

// From src/Resources/0x004E9CB0_ECResMan_TaskPool_Release.cpp
// FUNCTION: 0x004E9CB0
void ECResMan::TaskPool::Release(unsigned int* taskRef)
{
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core*)&unk10)->VectorIndexOf<unsigned int>(taskRef);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= unk20) {
        return;
    }
    ((TaskObj*)*taskRef)->Free(0);
    unk20 = unk20 - 1;
    *(unsigned int*)unk10.At(idx) = *(unsigned int*)unk10.At(unk20);
    *(unsigned int*)unk10.At(unk20) = *taskRef;
    *taskRef = 0;
}

// From src/Resources/0x004E9DD0_ECResMan_TaskPool_ReleaseAll.cpp
namespace ECResMan {
// FUNCTION: 0x004E9DD0
void TaskPool::ReleaseAll()
{
    unsigned int i = 0;
    if (unk20 > 0) {
        do {
            unsigned int* ref;
            if (i < unk10.size()) {
                ref = unk10.first + i;
            } else {
                ref = &std::vector<unsigned int>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}

}

// From src/Resources/0x004E9FD0_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004E9FD0
ECResMan::TaskPool::~TaskPool()
{
    ReleaseAll();
    unsigned i = 0;
    if (unk00.size() > 0) {
        do {
            ECMemory::operator_delete(*((ECBase::ECDynArray<void*>*)&unk00.first)->At(i));
            ++i;
        } while (i < unk00.size());
    }
}

// From src/Resources/0x004EA080_ECResMan_TaskPool_Grow.cpp
// FUNCTION: 0x004EA080
bool ECResMan::TaskPool::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    unsigned char* block = (unsigned char*)operator_new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    unk00.push_back(reinterpret_cast<void*&>(count));
    std::vector<unsigned int>& list = unk10;
    unsigned int idx = list.size();
    list.resize(idx + n);
    if (n > 0) {
        count = idx * 4;
        do {
            unsigned int* slot;
            if (list.first == 0 || idx >= list.size()) {
                slot = &std::vector<unsigned int>::s_default;
            } else {
                slot = list.first;
                _ReadWriteBarrier();
                (char*&)slot += count;
            }
            _ReadWriteBarrier();
            count += 4;
            *slot = (unsigned int)block;
            ++idx;
            block += 0x48;
            --n;
        } while (n != 0);
    }
    return true;
}

// From src/Resources/0x004EA130_ECResMan_TaskPool_Acquire.cpp
// FUNCTION: 0x004EA130
void* ECResMan::TaskPool::Acquire()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1)) {
        unsigned int count = unk10.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = (void*)*unk10.At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = (void*)unk10[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Resources/0x004EA220_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004EA220
ECResMan::TaskPool::TaskPool(unsigned int count)
    : unk00(0), unk10(0), unk20(0), mutex24(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}

// From src/Resources/0x004EA2B0_ECResMan_TaskPool_NewReadRequestTask.cpp
namespace ECResMan {
// FUNCTION: 0x004EA2B0
ReadRequestTask* TaskPool::NewReadRequestTask()
{
    ReadRequestTask* r = (ReadRequestTask*)Acquire();
    Slot s;
    s.p = r;
    if (r != 0) {
        TaskGuard g(r);
        r->ReadRequestTask::ReadRequestTask();
    }
    return r;
}

}


