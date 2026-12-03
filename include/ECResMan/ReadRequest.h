#pragma once

// Older callers rename the former local declarations while including this file.
#pragma push_macro("Mutex")
#pragma push_macro("Multithreading")
#undef Mutex
#undef Multithreading
#include "Multithreading/Mutex.h"

namespace ECResMan
{
class ReadRequest
{
  public:
    ReadRequest(void *resource);
    void *resource;              // +0x0 own, 2 files; also: ? unk0 (used, 1 files)
    int status;                  // +0x4 own, 3 files
    Multithreading::Mutex mutex; // +0x8 own, 4 files [width from tsv]
};
} // namespace ECResMan

#pragma pop_macro("Multithreading")
#pragma pop_macro("Mutex")
