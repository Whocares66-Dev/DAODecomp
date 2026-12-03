#include "StatsFloaty.h"
#include "GUI/FloatyPool.h"
#include "SubActionPool.h"

template __declspec(noinline) void std::vector<SubAction *>::resize(size_type n);
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
// ~SubActionPool 0x007A7840 tears both arrays down through ECDynArray.h's
// out-of-line destructor, which folds with vector::_Tidy (0x0046C760, one body
// across pointer types).
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

namespace Multithreading
{
}

namespace GUI
{
class StatsFloaty;
}

// From src/Game/0x0073C810_SubActionPool_Release.cpp
// FUNCTION: 0x0073C810
template <> void ChunkPool<SubAction>::Release(SubAction **record)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)records.IndexOf(*record);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*record)->FreeData();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *record;
    *record = 0;
}

// From src/Game/0x0073CF50_SubActionPool_Grow.cpp
// FUNCTION: 0x0073CF50
template <> bool ChunkPool<SubAction>::Grow(unsigned int count)
{
    if (count <= 1)
    {
        count = 1;
    }
    SubAction *p = (SubAction *)::operator new(count << 5);
    if (p == 0)
    {
        return false;
    }
    chunks.push_back((void *)p);
    unsigned int used = records.size();
    records.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (SubAction *)((char *)p + 0x20))
    {
        *records.GetOrDefault(used + i) = p;
    }
    return true;
}

// From src/Game/0x0073D230_SubActionPool_AllocateSubAction.cpp
// FUNCTION: 0x0073D230
template <> SubAction *ChunkPool<SubAction>::Acquire()
{
    SubAction *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *records.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(SubAction **)records.GetAt(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Game/0x0073D470_SubActionPool_New.cpp
// FUNCTION: 0x0073D470
SubAction *SubActionPool::New()
{
    SubAction *sub = Acquire();
    if (sub != 0)
    {
        new (sub) SubAction();
    }
    return sub;
}

// FUNCTION: 0x007A73F0
template <> void ChunkPool<SubAction>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            SubAction **ref;
            if (i < records.Count())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<SubAction *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}
// From src/Game/0x007A7840_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A7840
template <> ChunkPool<SubAction>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// From src/Game/0x007A98C0_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A98C0
template <> ChunkPool<SubAction>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
