#pragma once

// Older callers rename the former local declarations while including this file.
#pragma push_macro("Mutex")
#pragma push_macro("Multithreading")
#undef Mutex
#undef Multithreading
#include "Multithreading/Mutex.h"
class Resource;

namespace ECResMan
{
class ReadRequest
{
  public:
    ReadRequest(Resource *resource);
    Resource *resource;              // +0x0
    int status;                  // +0x4
    Multithreading::Mutex mutex; // +0x8
};
} // namespace ECResMan

#pragma pop_macro("Multithreading")
#pragma pop_macro("Mutex")
