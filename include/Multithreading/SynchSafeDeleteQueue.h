#pragma once

#include <vector>
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Mutex.h"
#include <algorithm>

namespace Multithreading
{
class ReferencedObject
{
  public:
    virtual ~ReferencedObject();
    virtual bool IsReferenced();
};
} // namespace Multithreading

namespace Multithreading
{
class SynchSafeDeleteQueue
{
  public:
    static bool IsStillReferenced(ReferencedObject *obj);
    void Remove(void *p);
    ~SynchSafeDeleteQueue();
    void DeleteUnreferenced(bool param_1);
    SynchSafeDeleteQueue();
    static SynchSafeDeleteQueue *Get();
    void Add(void *p);
    std::vector<void *> queue; // +0x0
    Mutex drainMutex;          // +0x10
    Mutex addMutex;            // +0x30
    unsigned char flag;        // +0x50
    char pad_0051[0x3];        // +0x51 to the end, unproven
};
} // namespace Multithreading
