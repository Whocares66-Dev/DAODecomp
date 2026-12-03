#pragma once

#include "Fesl/FeslUnknown_0042A150.h"

namespace Fesl
{

class StateHandler;
class FeslUnknown_0041D430;

// The executable installs vftable 0x00AE4580. The constructor at
// 0x00435190 initializes its next base at +0x2C.
class FeslUnknown_0042C430
{
  public:
    FeslUnknown_0042C430(); // 0x0042EF70
    virtual __forceinline ~FeslUnknown_0042C430()
    {
    } // 0x0042EB70 (scalar deleting)
    virtual void FUN_0042C430(unsigned key, int arg); // 0x0042C430

    void FUN_0042EFB0(unsigned key, StateHandler *handler); // 0x0042EFB0
    void FUN_0042C420();                                    // 0x0042C420: the destructor body, called out of line by ConnectionStateMachine's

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
    FeslUnknown_0042A150 table;

  public:
    FeslUnknown_0041D430 *activeHandler; // +0x24
    int unk28;
};

typedef char FeslUnknown_0042C430Size[sizeof(FeslUnknown_0042C430) == 0x2C ? 1 : -1];

} // namespace Fesl
