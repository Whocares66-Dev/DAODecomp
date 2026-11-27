#pragma once
#include "gfx/GRefCount.h"

__forceinline void *GRefCountAlloc(unsigned size,
                                   void *(__stdcall *allocate)(UPInt)) {
  GRefCountBaseImpl *memory = static_cast<GRefCountBaseImpl *>(allocate(size));
  if (memory) {
    GRefCountBaseImpl::InitNewRefCountMem(memory);
  }
  return memory;
}
