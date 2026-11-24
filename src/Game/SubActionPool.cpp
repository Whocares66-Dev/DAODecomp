#include "SubActionPool.h"

// Called out of line in the exe: push_back 0x006F1340, resize 0x0063D330, and the unsigned vector's size 0x0067D390
// (the destructor reads the blocks' count through it).
template<> void std::vector<void*>::push_back(void* const& value);
template<> void std::vector<SubAction*>::resize(size_type n);
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
// ~SubActionPool 0x007A7840 tears both arrays down with the out-of-line _Tidy (0x0046C760, folded across pointer
// types) and no exception state of their own: the arrays' destructors are inline here (as in CSAreaList.h).
template<> void std::vector<void*>::_Tidy() throw();
template<> void std::vector<SubAction*>::_Tidy() throw();
template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> inline ECBase::ECDynArray<SubAction*>::~ECDynArray() {}
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}


struct Core {
    template<class T> int VectorIndexOf(T* value);
};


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
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = (SubAction*)*record;
    *record = 0;
}

// From src/Game/0x0073CF50_SubActionPool_Grow.cpp
// FUNCTION: 0x0073CF50
unsigned char SubActionPool::Grow(unsigned int count)
{
    if (count <= 1) {
        count = 1;
    }
    SubAction* p = (SubAction*)::operator new(count << 5);
    if (p == 0) {
        return 0;
    }
    blocks.push_back((void*)p);
    unsigned int used = records.size();
    records.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (SubAction*)((char*)p + 0x20)) {
        *records.GetOrDefault(used + i) = p;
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
            result = *records.GetOrDefault(idx);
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
            if (i < records.Count()) {
                ref = (unsigned int*)(records.RawFirst() + i);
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
            ::operator delete(blocks[i]);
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

