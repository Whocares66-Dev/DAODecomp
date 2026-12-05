// Template specializations for ChunkPool<Renderer::LightState> (0x00577FC0, 0x00578080).

#include "ChunkPool.h"
#include "Multithreading/ScopedLock.h"
#include "Renderer/LightState.h"
#include <new>

template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

// From src/Rendering/0x00577FC0_Renderer_LightStatePool_Grow.cpp
// FUNCTION: 0x00577FC0
template <> bool ChunkPool<Renderer::LightState>::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    Renderer::LightStateOwner *p = (Renderer::LightStateOwner *)::operator new(n * sizeof(Renderer::LightStateOwner));
    if (!p)
        return false;
    chunks.push_back(p);
    unsigned int used = records.InlineSize();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        records[used + i] = p;
    return true;
}

// From src/Rendering/0x00578080_Renderer_LightStatePool_Acquire.cpp
// FUNCTION: 0x00578080
template <> Renderer::LightState *ChunkPool<Renderer::LightState>::Acquire()
{
    Renderer::LightState *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.InlineSize();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = records[idx];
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
                result = *(Renderer::LightState **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
