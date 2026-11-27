#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "Fesl/Allocator.h"

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

struct FeslHandlerNode;

// The table at +4 is passed to 0x0042A150 and 0x0042A1B0.
// The caller at 0x0042C430 reads the next member at +0x24.
struct FeslUnknown_0042A150 {
    __forceinline ~FeslUnknown_0042A150() { FUN_0042A150(); }
    void FUN_00421420(FeslHandlerNode** table, unsigned count); // 0x00421420
    void FUN_0042A150(); // 0x0042A150

    unsigned unk00;
    FeslHandlerNode** buckets;
    unsigned bucketCount;
    unsigned count;
    volatile float unk10;
    volatile float unk14;
    unsigned unk18;
    char pad1C[4];
};

// The executable installs vftable 0x00AE4580. The constructor at
// 0x00435190 initializes its next base at +0x2C.
class FeslUnknown_0042C430 {
public:
    FeslUnknown_0042C430();                            // 0x0042EF70
    virtual __forceinline ~FeslUnknown_0042C430() {}   // 0x0042EB70 (scalar deleting)
    virtual void FUN_0042C430(unsigned key, int arg);  // 0x0042C430

    static __forceinline void operator delete(void* p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }

private:
    FeslUnknown_0042A150 table;
    void* activeHandler;                              // +0x24
    int unk28;
};

typedef char FeslUnknown_0042C430Size[sizeof(FeslUnknown_0042C430) == 0x2C ? 1 : -1];

}
