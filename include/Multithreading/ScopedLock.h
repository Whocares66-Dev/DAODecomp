#pragma once

#include <Multithreading/Mutex.h>

namespace Multithreading
{
class ScopedLock
{
  public:
    ScopedLock(void *mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    char unk0;    // +0x0 own, 36 files [type?]; also: int unk0 (used, 10 files),
                  // void* mutex (used, 1 files), int a (used, 1 files)
    Mutex *mutex; // +0x4 own, 7 files; also: int unk4 (used, 25 files), void*
                  // mutex (used, 12 files), int state (used, 1 files)
};
} // namespace Multithreading
