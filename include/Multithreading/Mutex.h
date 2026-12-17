#pragma once

#include <windows.h>

namespace Multithreading
{
class Mutex
{
  public:
    Mutex(bool recursive, int unused);
    bool Lock(int timeout);
    bool Unlock();
    void SetLockLevel(int level); // 0x00455850 (folded Stub::NoOp_4)
    ~Mutex();
    CRITICAL_SECTION criticalSection; // +0x0
    unsigned int lockCount;           // +0x18
    unsigned char recursive;          // +0x1C
};
} // namespace Multithreading
