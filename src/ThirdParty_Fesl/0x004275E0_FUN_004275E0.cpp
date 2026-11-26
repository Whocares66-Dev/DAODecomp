// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_00422BF0 {
public:
    FeslUnknown_00422BF0();
    virtual ~FeslUnknown_00422BF0();

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_00422BF0 (vftable 0x00AE2F5C, slot 11; calls 0x00422C90).
// FUNCTION: 0x004275E0 Fesl::FeslUnknown_00422BF0::`scalar deleting destructor'
FeslUnknown_00422BF0::FeslUnknown_00422BF0() {}

}
