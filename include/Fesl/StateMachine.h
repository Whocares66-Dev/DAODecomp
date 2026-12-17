#pragma once

#include <EASTL/hash_map.h>
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

class ConnectionStateHandler;
class StateHandler;

// The executable installs vftable 0x00AE4580. The constructor at
// 0x00435190 initializes its next base at +0x2C.
class StateMachine
{
  public:
    StateMachine();                                         // 0x0042EF70
    virtual ~StateMachine();                                // 0x0042C420 (scalar deleting 0x0042EB70)
    virtual void EnterState(unsigned key, const void *arg); // 0x0042C430

    void RegisterHandler(unsigned key, StateHandler *handler); // 0x0042EFB0

    static void operator delete(void *p)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            g_feslAllocator->vf08_Free(p, 0);
        else
            free(p);
    }

  protected:
    typedef eastl::hash_map<unsigned, StateHandler *> HandlerMap;
    HandlerMap table; // +0x04

  public:
    ConnectionStateHandler *activeHandler; // +0x24
    int previousKey;                       // +0x28, key of the handler left last (-1 before the first change)
};

} // namespace Fesl
