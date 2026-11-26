// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_0042F830 {
public:
    FeslUnknown_0042F830();
    virtual ~FeslUnknown_0042F830();

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_0042F830 (vftable 0x00AE4968, slot 0; calls 0x0042F830).
// FUNCTION: 0x0042FFB0 Fesl::FeslUnknown_0042F830::`scalar deleting destructor'
FeslUnknown_0042F830::FeslUnknown_0042F830() {}

}
