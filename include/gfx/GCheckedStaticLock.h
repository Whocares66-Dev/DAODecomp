#pragma once
#include "gfx/GAtomic.h"
#include "gfx/GDebug.h"

// The lock of the standard and debug allocators' block lists: a GLock and a flag set once it is constructed
// (0x00C1D9A0, built by the initializer 0x00ACE3F0, which sets +0x14 after the GLock constructor).
class CheckedStaticLock
{
  public:
    GLock Lock;
    bool Initialized;

    CheckedStaticLock()
    {
        Initialized = 1;
    }
    ~CheckedStaticLock()
    {
        Initialized = 0;
    }

    inline GLock *GetLock()
    {

        GASSERT(Initialized == 1);
        return &Lock;
    }
};

extern CheckedStaticLock AllocListLock;
