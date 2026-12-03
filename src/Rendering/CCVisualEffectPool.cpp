#include <CCVisualEffectPool.h>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

template __declspec(noinline) void std::vector<CCVisualEffect *>::resize(size_type n);
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// From src/Rendering/0x0079D880_CCVisualEffectPool_Release.cpp
// FUNCTION: 0x0079D880
void CCVisualEffectPool::Release(void *effectSlot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = slots.IndexOf(*static_cast<CCVisualEffect **>(effectSlot));
    if (idx == 0xffffffff)
        return;
    if (idx >= inUse)
        return;
    CCVisualEffect **slot = (CCVisualEffect **)effectSlot;
    (*slot)->~CCVisualEffect();
    inUse = inUse - 1;
    *slots.GetOrDefault(idx) = *slots.GetOrDefault(inUse);
    *slots.GetOrDefault(inUse) = *slot;
    *slot = 0;
}

// From src/Rendering/0x0079D9A0_CCVisualEffectPool_ReleaseAll.cpp
// FUNCTION: 0x0079D9A0
void CCVisualEffectPool::ReleaseAll()
{
    unsigned int i = 0;
    if (inUse > 0)
    {
        do
        {
            CCVisualEffect **ref;
            if (i < slots.Count())
            {
                ref = slots.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<CCVisualEffect *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < inUse);
    }
    inUse = 0;
}
// From src/Rendering/0x0079DAE0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079DAE0
CCVisualEffectPool::~CCVisualEffectPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(blocks[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// From src/Rendering/0x0079E1F0_CCVisualEffectPool_Grow.cpp
// FUNCTION: 0x0079E1F0
bool CCVisualEffectPool::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    CCVisualEffect *p = (CCVisualEffect *)::operator new(n * sizeof(CCVisualEffect));
    if (!p)
        return false;
    blocks.push_back(p);
    unsigned int used = slots.size();
    slots.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        *slots.GetOrDefault(used + i) = p;
    return true;
}

// From src/Rendering/0x0079E2B0_CCVisualEffectPool_Acquire.cpp
// FUNCTION: 0x0079E2B0
CCVisualEffect *CCVisualEffectPool::Acquire()
{
    CCVisualEffect *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = slots.size();
        unsigned int idx = inUse;
        if (idx < count)
        {
            inUse = idx + 1;
            result = *slots.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = inUse;
                inUse = idx + 1;
                result = *(CCVisualEffect **)slots.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Rendering/0x0079E6A0_CCVisualEffectPool_CCVisualEffectPool.cpp
// FUNCTION: 0x0079E6A0
CCVisualEffectPool::CCVisualEffectPool(unsigned int n) : blocks(0), slots(0), inUse(0), mutex(false, 0)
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
