#pragma once

#include <Multithreading/Mutex.h>

namespace Multithreading
{
class ScopedLock
{
  public:
    ScopedLock(Multithreading::Mutex *mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    char unk0;    // +0x0
    Mutex *mutex; // +0x4
};
} // namespace Multithreading
