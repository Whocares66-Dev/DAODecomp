#pragma once

#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "ECResMan/ReadRequestTask.h"

namespace ECResMan
{
class TaskPool
{
  public:
    void Release(ReadRequestTask **taskRef); // 0x004E9CB0
    void ReleaseAll();                       // 0x004E9DD0
    ~TaskPool();                             // 0x004E9FD0
    TaskPool(unsigned int initialCount);     // 0x004EA220
    bool Grow(unsigned int count);           // 0x004EA080
    void *Acquire();                         // 0x004EA130
    ReadRequestTask *NewReadRequestTask();   // 0x004EA2B0

    ECBase::ECDynArray<void *> allocationBlocks;     // +0x00
    ECBase::ECDynArray<ReadRequestTask *> taskSlots; // +0x10
    unsigned int activeTaskCount;                    // +0x20
    Multithreading::Mutex mutex24;                   // +0x24
};
} // namespace ECResMan
