#include "Renderer/LightStatePool.h"
#include "GraphicsStructures/ObjectParams.h"

#include <stddef.h>

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::LightState *>::_Tidy();
template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);
template __declspec(noinline) std::vector<void *>::size_type std::vector<void *>::size() const;

namespace
{
typedef Renderer::LightStatePool StdLayoutClass0;
typedef char StdOffset0_items[offsetof(StdLayoutClass0, items) == 0x0 ? 1 : -1];
typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, freeList) == 0x10 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];
} // namespace

// From src/Rendering/0x00574DD0_Renderer_LightStatePool_Release.cpp
// FUNCTION: 0x00574DD0
void Renderer::LightStatePool::Release(void *item)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = freeList.IndexOf(*(LightState **)item);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    (*(LightState **)item)->~LightState();
    --count;
    LightState **src = &freeList[count];
    LightState **dst = &freeList[idx];
    *dst = *src;
    src = &freeList[count];
    *src = *(LightState **)item;
    *(LightState **)item = 0;
}

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp
namespace Renderer
{
// FUNCTION: 0x00574EF0
void LightStatePool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            LightState **ref;
            if (i < freeList.InlineSize())
            {
                ref = freeList.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<LightState *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}
} // namespace Renderer

// From src/Rendering/0x00575560_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x00575560
Renderer::LightStatePool::~LightStatePool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (items.size() > 0)
    {
        do
        {
            ::operator delete(items[i]);
            ++i;
        } while (i < items.size());
    }
}

// The lightmap atlas array's vector destructor: out of line, called from
// ObjectParams' destructor (which only declares this specialization).
// FUNCTION: 0x00575740 std::vector<MeshLightmapRecord>::~vector
template __declspec(noinline) std::vector<MeshLightmapRecord>::~vector();

// From src/Rendering/0x00577FC0_Renderer_LightStatePool_Grow.cpp
// FUNCTION: 0x00577FC0
bool Renderer::LightStatePool::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    LightStateOwner *p = (LightStateOwner *)::operator new(n * sizeof(LightStateOwner));
    if (!p)
        return false;
    items.push_back(p);
    unsigned int used = freeList.InlineSize();
    freeList.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        freeList[used + i] = p;
    return true;
}

// From src/Rendering/0x00578080_Renderer_LightStatePool_Acquire.cpp
// FUNCTION: 0x00578080
void *Renderer::LightStatePool::Acquire()
{
    LightState *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = freeList.InlineSize();
        unsigned int idx = unk20;
        if (idx < count)
        {
            unk20 = idx + 1;
            result = freeList[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = unk20;
                unk20 = idx + 1;
                result = *(LightState **)freeList.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Rendering/0x005793F0_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x005793F0
Renderer::LightStatePool::LightStatePool(unsigned int count) : unk20(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// From src/Rendering/0x00579480_Renderer_LightStatePool_AcquireConstructed.cpp
// FUNCTION: 0x00579480
Renderer::LightState *Renderer::LightStatePool::AcquireConstructed()
{
    LightState *p = (LightState *)Acquire();
    if (p)
        new (p) LightState;
    return p;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
