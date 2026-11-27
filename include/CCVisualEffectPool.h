#pragma once
#include "Multithreading/Mutex.h"
#include "ECBase/ECDynArray.h"
class VisualEffectParams;
class CCVisualEffect {
public:
    CCVisualEffect(int flags);
    virtual ~CCVisualEffect();
    bool LoadFromRow(VisualEffectParams* descriptor, void* crustTarget, float size);  // 0x007EA550
    char pad[0x448];
    unsigned int row;  // +0x44C
    char pad450[0x10];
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
