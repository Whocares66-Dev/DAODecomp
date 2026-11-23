#include "../../include/SubActionPool.h"
#include <xutility>

template<class T>
inline T& ECBase::ECDynArray<T>::operator[](unsigned int n) {
    if (!(n < size())) _invalid_parameter_noinfo();
    return first[n];
}
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}


struct Core {
    template<class T> int VectorIndexOf(T* value);
};

void* __cdecl operator_new(unsigned int size);

namespace GUI {
class StatsFloaty;
}

namespace GUI {
class StatsFloaty {
public:
    StatsFloaty();
};
}

namespace GUI {
template <class T>
class FloatyPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<StatsFloaty*> items;
    unsigned int count;
    void Release(void* floatyRef);
    void ReleaseAll();
};
}

void operator_delete(void* p);

// From src/Game/0x0073C810_SubActionPool_Release.cpp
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

// From src/Game/0x0073CF50_SubActionPool_Grow.cpp
// FUNCTION: 0x0073CF50
unsigned char SubActionPool::Grow(unsigned int count)
{
    if (count <= 1) {
        count = 1;
    }
    SubAction* p = (SubAction*)operator_new(count << 5);
    if (p == 0) {
        return 0;
    }
    blocks.push_back((void*)p);
    unsigned int used = records.size();
    records.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (SubAction*)((char*)p + 0x20)) {
        *(SubAction**)records.GetAt(used + i) = p;
    }
    return 1;
}

// From src/Game/0x0073D230_SubActionPool_AllocateSubAction.cpp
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

// From src/Game/0x0073D470_SubActionPool_New.cpp
// FUNCTION: 0x0073D470
void* SubActionPool::New()
{
    SubAction* sub = (SubAction*)AllocateSubAction();
    if (sub != 0) {
        new (sub) SubAction();
    }
    return sub;
}

// FUNCTION: 0x007A73F0
void SubActionPool::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0) {
        do {
            unsigned int* ref;
            if (i < records.inl_size()) {
                ref = (unsigned int*)(records.first + i);
            } else {
                ref = (unsigned int*)&ECBase::ECDynArray<SubAction*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}
// From src/Game/0x007A7840_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A7840
SubActionPool::~SubActionPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)this)->size() > 0) {
        do {
            operator_delete(blocks.At(i));
            ++i;
        } while (i < ((std::vector<unsigned int>*)this)->size());
    }
}

// From src/Game/0x007A98C0_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A98C0
SubActionPool::SubActionPool(unsigned int count)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}

