#pragma once
// RunCurrentCommand still renames the pool's former local SubAction
// declaration.
#pragma push_macro("SubAction")
#undef SubAction
#include "SubAction.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"

// The sub-action records: blocks of 0x20-byte SubActions (blocks), the records
// handed out (records, the first usedCount in use), guarded by a mutex. Both
// arrays are ECDynArrays: the constructor 0x007A98C0 builds them with
// ECDynArray(unsigned int) 0x005D27A0, and ReleaseAll 0x007A73F0 falls back to
// ECDynArray<SubAction*>::s_default.
class SubActionPool
{
  public:
    void Release(unsigned int *record);
    SubActionPool(unsigned int count);
    ~SubActionPool();
    unsigned char Grow(unsigned int count);
    void *AllocateSubAction();
    void *New();
    void ReleaseAll();
    ECBase::ECDynArray<void *> blocks;       // +0x00
    ECBase::ECDynArray<SubAction *> records; // +0x10
    unsigned int usedCount;                  // +0x20
    Multithreading::Mutex mutex;             // +0x24
};
#pragma pop_macro("SubAction")
