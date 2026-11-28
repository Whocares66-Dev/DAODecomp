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
    ~Mutex();
    char criticalSection[24]; // +0x0 own, 1 files; also: int unk0 (used, 2
                              // files), int[8] unk (used, 1 files), int[7] unk
                              // (used, 1 files)
    unsigned int lockCount;   // +0x18 own, 4 files
    unsigned char recursive;  // +0x1C own, 3 files; also: uint8_t recursive
                              // (structs.csv, 1 files)
    char pad_001D[0x3];       // +0x1D to the end, unproven
};
} // namespace Multithreading
