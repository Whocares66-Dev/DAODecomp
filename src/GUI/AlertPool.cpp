#include <AlertPool.h>
// The consolidated header already supplies Mutex with the pool's layout.
#pragma include_alias(<Multithreading/Mutex.h>, <AlertPool.h>)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

class Core { public: template<class T> int VectorIndexOf(T*); };
namespace GUI {
class StatsFloaty { public: StatsFloaty(); };
template<class T> class FloatyPool {
public:
 char pad0[0x10]; std::vector<unsigned int> freeList; unsigned int count;
 void Release(void*); void ReleaseAll(); bool Grow(unsigned int);
};
}
void operator_delete(void*);
void* __cdecl operator_new(unsigned int);
// From src/GUI/0x00628650_AlertPool_Release.cpp
// FUNCTION: 0x00628650
void AlertPool::Release(void** alert)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = ((Core*)&freeList)->VectorIndexOf<unsigned int>((unsigned int*)alert);
    if (idx == 0xffffffff)
        return;
    if (idx >= (unsigned int)count)
        return;
    ((Alert*)*alert)->vf10(0);
    count = count - 1;
    (*(ECBase::ECDynArray<Alert*>*)(&freeList)).Get(idx) = (*(ECBase::ECDynArray<Alert*>*)(&freeList)).Get(count);
    (*(ECBase::ECDynArray<Alert*>*)(&freeList)).Get(count) = (Alert*)*alert;
    *alert = 0;
}

// From src/GUI/0x00628770_AlertPool_ReleaseAll.cpp
// FUNCTION: 0x00628770
void AlertPool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            Alert** ref;
            if (i < freeList.items.size()) {
                ref = (Alert**)freeList.items.first + i;
            } else {
                ref = &ECBase::ECDynArray<Alert*>::s_default;
            }
            Release((void**)ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}


// From src/GUI/0x006289E0_AlertPool_AlertPool.cpp
// FUNCTION: 0x006289E0
AlertPool::~AlertPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (items.size() > 0) {
        do {
            operator_delete(items.At(i));
            ++i;
        } while (i < items.size());
    }
}

// From src/GUI/0x00628B10_AlertPool_Grow.cpp
// FUNCTION: 0x00628B10
bool AlertPool::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1) {
        cnt = 1;
    }
    void* p = operator_new(cnt * 0x180);
    if (p == 0) {
        return false;
    }
    n = (unsigned int)p;
    ((std::vector<unsigned int>*)this)->push_back(n);
    std::vector<unsigned int>* fl = (std::vector<unsigned int>*)&freeList;
    unsigned int idx = fl->items.size();
    fl->resize(idx + cnt);
    if (cnt > 0) {
        n = idx * 4;
        do {
            GUI::MessageFloaty** slot;
            fl->items.AtOffset(idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (GUI::MessageFloaty*)p;
            idx = idx + 1;
            p = (char*)p + 0x180;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}


// From src/GUI/0x00628BC0_AlertPool_Acquire.cpp
// FUNCTION: 0x00628BC0
Alert* AlertPool::Acquire()
{
    Alert* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int cap = (*(ECBase::ECDynArray<Alert*>*)(&freeList)).size();
        unsigned int idx = (unsigned int)count;
        if (idx < cap) {
            count = (int)(idx + 1);
            result = (*(ECBase::ECDynArray<Alert*>*)(&freeList)).Get(idx);
        } else {
            unsigned int n = (cap > 1) ? cap : 1;
            if (Grow(n)) {
                unsigned int idx2 = (unsigned int)count;
                count = (int)(idx2 + 1);
                result = *(*(ECBase::ECDynArray<Alert*>*)(&freeList)).At(idx2);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/GUI/0x00629430_AlertPool_AlertPool.cpp
// FUNCTION: 0x00629430
AlertPool::AlertPool(unsigned int initialCount)
    : items(0), freeList(0), count(0), mutex(false, 0)
{
    if (initialCount > 0) {
        Grow(initialCount);
    }
}

// From src/GUI/0x006294C0_AlertPool_NewAlert.cpp
// FUNCTION: 0x006294C0
Alert* AlertPool::NewAlert()
{
    Alert* p = Acquire();
    if (p) {
        new (p) Alert();
    }
    return p;
}
