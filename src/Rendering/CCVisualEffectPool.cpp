#include <CCVisualEffectPool.h>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

template __declspec(noinline) void std::vector<CCVisualEffect *>::resize(size_type n);
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// From src/Rendering/0x0079D880_CCVisualEffectPool_Release.cpp
// FUNCTION: 0x0079D880
template <> void ChunkPool<CCVisualEffect>::Release(CCVisualEffect **effectSlot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = records.IndexOf(*effectSlot);
    if (idx == 0xffffffff)
        return;
    if (idx >= usedCount)
        return;
    CCVisualEffect **slot = effectSlot;
    (*slot)->~CCVisualEffect();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *slot;
    *slot = 0;
}

// From src/Rendering/0x0079D9A0_CCVisualEffectPool_ReleaseAll.cpp
// FUNCTION: 0x0079D9A0
template <> void ChunkPool<CCVisualEffect>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            CCVisualEffect **ref;
            if (i < records.Count())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<CCVisualEffect *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}
// From src/Rendering/0x0079DAE0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079DAE0
template <> ChunkPool<CCVisualEffect>::~ChunkPool()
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

// From src/Rendering/0x0079E1F0_CCVisualEffectPool_Grow.cpp
// FUNCTION: 0x0079E1F0
template <> bool ChunkPool<CCVisualEffect>::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    CCVisualEffect *p = (CCVisualEffect *)::operator new(n * sizeof(CCVisualEffect));
    if (!p)
        return false;
    chunks.push_back(p);
    unsigned int used = records.size();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        *records.GetOrDefault(used + i) = p;
    return true;
}

// From src/Rendering/0x0079E2B0_CCVisualEffectPool_Acquire.cpp
// FUNCTION: 0x0079E2B0
template <> CCVisualEffect *ChunkPool<CCVisualEffect>::Acquire()
{
    CCVisualEffect *result = 0;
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
                result = *(CCVisualEffect **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Rendering/0x0079E6A0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079E6A0
template <> ChunkPool<CCVisualEffect>::ChunkPool(unsigned int n) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (n > 0)
        Grow(n);
}

// From src/Rendering/0x0079E730_CCVisualEffectPool_NewEffect.cpp
// FUNCTION: 0x0079E730
CCVisualEffect *CCVisualEffectPool::NewEffect()
{
    CCVisualEffect *e = Acquire();
    if (e)
        new (e) CCVisualEffect(-1);
    return e;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
