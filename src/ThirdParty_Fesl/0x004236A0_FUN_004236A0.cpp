// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_0041E4B0 {
public:
    FeslUnknown_0041E4B0();
    virtual ~FeslUnknown_0041E4B0();

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_0041E4B0 (vftable 0x00AE1C50, slot 0; calls 0x0041E4B0).
// FUNCTION: 0x004236A0 Fesl::FeslUnknown_0041E4B0::`scalar deleting destructor'
FeslUnknown_0041E4B0::FeslUnknown_0041E4B0() {}

}
