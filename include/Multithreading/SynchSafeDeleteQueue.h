#pragma once

#include <vector>
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Mutex.h"
#include <algorithm>

namespace Multithreading
{
class SynchSafePointerListBase;

class SynchSafeDeleteQueue
{
  public:
    static bool IsStillReferenced(SynchSafePointerListBase *obj);
    void Remove(const SynchSafePointerListBase *p); // 0x004CAAE0
    ~SynchSafeDeleteQueue();
    void DeleteUnreferenced(bool drainAll);
    SynchSafeDeleteQueue();
    static SynchSafeDeleteQueue *Get();
    void Add(SynchSafePointerListBase *p);
    std::vector<SynchSafePointerListBase *> queue; // +0x0
    Mutex drainMutex;                              // +0x10
    Mutex addMutex;                                // +0x30
    unsigned char flag;                            // +0x50
    char pad_0051[0x3];                            // +0x51 to the end, unproven
};
} // namespace Multithreading
