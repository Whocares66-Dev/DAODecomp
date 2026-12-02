#pragma once
#include <windows.h>
#include <new>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/LightState.h"

namespace Renderer
{
class LightStatePool
{
  public:
    ECBase::ECDynArray<void *> items;
    ECBase::ECDynArray<LightState *> freeList;
    union {
        unsigned int count;
        unsigned int unk20;
    };
    Multithreading::Mutex mutex;

    LightStatePool(unsigned int count);
    ~LightStatePool();
    void Release(void *item);
    void ReleaseAll();
    bool Grow(unsigned int n);
    void *Acquire();
    LightState *AcquireConstructed();
};
} // namespace Renderer
