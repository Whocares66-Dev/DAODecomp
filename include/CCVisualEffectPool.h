#pragma once
#include "Multithreading/Mutex.h"
#include "ECBase/ECDynArray.h"
class CCVisualEffect {
public:
    CCVisualEffect(int flags);
    virtual ~CCVisualEffect();
    char pad[0x45c];
};

// Blocks of effects (blocks), the effect slots handed out (slots, the first inUse in use), guarded by a mutex.
class CCVisualEffectPool {
public:
    void Release(void* effectSlot);
    ~CCVisualEffectPool();
    void ReleaseAll();
    bool Grow(unsigned int n);
    CCVisualEffect* Acquire();
    CCVisualEffectPool(unsigned int n);
    CCVisualEffect* NewEffect();
    ECBase::ECDynArray<void*> blocks;
    ECBase::ECDynArray<CCVisualEffect*> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;
};
