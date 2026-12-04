#pragma once

#include "dao_vc8_intrin.h"
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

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
    char criticalSection[24]; // +0x0
    unsigned int lockCount;   // +0x18
    unsigned char recursive;  // +0x1C
    char pad_001D[0x3];       // +0x1D to the end, unproven
};
} // namespace Multithreading
