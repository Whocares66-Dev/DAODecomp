#pragma once

#include <vector>
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include <algorithm>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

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
    std::vector<void *> queue; // +0x0 own, 3 files; also: ? queue (own, 1 files)
    Mutex drainMutex;          // +0x10 own, 4 files [width from tsv]; also: Mutex mutex
                               // (used, 4 files), Multithreading::Mutex drainMutex
                               // (structs.csv, 1 files)
    Mutex addMutex;            // +0x30 own, 4 files [width from tsv]; also:
                               // Multithreading::Mutex addMutex (structs.csv, 1 files)
    unsigned char flag;        // +0x50 own, 4 files; also: bool flag50 (used, 1 files)
    char pad_0051[0x3];        // +0x51 to the end, unproven
};
} // namespace Multithreading
