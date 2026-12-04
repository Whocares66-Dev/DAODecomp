#pragma once

#include "Fesl/HandlerMap.h"

namespace Fesl
{

class StateHandler;
class ConnectionStateHandler;

// The executable installs vftable 0x00AE4580. The constructor at
// 0x00435190 initializes its next base at +0x2C.
class StateMachine
{
  public:
    StateMachine();                                         // 0x0042EF70
    virtual ~StateMachine();                                // 0x0042C420 (scalar deleting 0x0042EB70)
    virtual void EnterState(unsigned key, const void *arg); // 0x0042C430

    void RegisterHandler(unsigned key, StateHandler *handler); // 0x0042EFB0

    static __forceinline void operator delete(void *p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }

  protected:
    HandlerMap table;

  public:
    ConnectionStateHandler *activeHandler; // +0x24
    int unk28;
};

typedef char StateMachineSize[sizeof(StateMachine) == 0x2C ? 1 : -1];

} // namespace Fesl
