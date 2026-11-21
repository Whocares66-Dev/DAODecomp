#include "../../include/Renderer/LightStatePool.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

class Core { public: template<class T> int VectorIndexOf(T* value); };

void operator_delete(void* p);

void* __cdecl operator_new(unsigned int size);

#include <stddef.h>
namespace {
typedef Renderer::LightStatePool StdLayoutClass0;
typedef char StdOffset0_items[offsetof(StdLayoutClass0, items) == 0x0 ? 1 : -1];
typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, freeList) == 0x10 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];
}

// From src/Rendering/0x00574DD0_Renderer_LightStatePool_Release.cpp
// FUNCTION: 0x00574DD0
void Renderer::LightStatePool::Release(void* item) {
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 unsigned int idx = ((Core*)&freeList)->VectorIndexOf((unsigned int*)item);
 if (idx == 0xffffffff) return;
 if (idx >= count) return;
 (*(LightState**)item)->~LightState();
 --count;
 LightState** src = ((ECBase::ECDynArray<LightState*>*)&freeList)->At(count);
 LightState** dst = ((ECBase::ECDynArray<LightState*>*)&freeList)->At(idx);
 *dst = *src;
 src = ((ECBase::ECDynArray<LightState*>*)&freeList)->At(count);
 *src = *(LightState**)item;
 *(LightState**)item = 0;
}

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp
namespace Renderer {
// FUNCTION: 0x00574EF0
void LightStatePool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            LightState** ref;
            if (i < freeList.inl_size()) {
                ref = (LightState**)(freeList.first + i);
            } else {
                ref = &ECBase::ECDynArray<LightState*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

}

// From src/Rendering/0x00575560_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x00575560
Renderer::LightStatePool::~LightStatePool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (items.size() > 0) {
        do {
            operator_delete((void*)items.At(i));
            ++i;
        } while (i < items.size());
    }
}

// From src/Rendering/0x00577FC0_Renderer_LightStatePool_Grow.cpp
// FUNCTION: 0x00577FC0
bool Renderer::LightStatePool::Grow(unsigned int n) {
    if (n <= 1) n = 1;
    LightState* p = (LightState*)operator_new(n * sizeof(LightState));
    if (!p) return false;
    items.push_back(p);
    unsigned int used = freeList.inl_size();
    freeList.resize(used+n);
    for (unsigned int i=0; i<n; ++i, ++p)
        freeList.Get(used+i)=(unsigned int)p;
    return true;
}

// From src/Rendering/0x00578080_Renderer_LightStatePool_Acquire.cpp
// FUNCTION: 0x00578080
void* Renderer::LightStatePool::Acquire()
{
    LightState* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = freeList.inl_size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = *(LightState**)((ECBase::ECDynArray<LightState*>*)&freeList)->At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = *(LightState**)((ECBase::ECDynArray<LightState*>*)&freeList)->At(idx);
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
    if (count > 0) {
        Grow(count);
    }
}

// From src/Rendering/0x00579480_Renderer_LightStatePool_AcquireConstructed.cpp
// FUNCTION: 0x00579480
Renderer::LightState* Renderer::LightStatePool::AcquireConstructed() {
    LightState* p = (LightState*)Acquire();
    if (p) new (p) LightState;
    return p;
}




