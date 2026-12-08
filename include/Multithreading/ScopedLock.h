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
    char locked;  // +0x0: 1 while this object holds the mutex
    Mutex *mutex; // +0x4
};
} // namespace Multithreading
