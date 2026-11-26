// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_00421610 {
public:
    FeslUnknown_00421610();
    virtual ~FeslUnknown_00421610() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_00421610 (abstract base vftable 0x00AE1988, slot 0).
// FUNCTION: 0x00421610 Fesl::FeslUnknown_00421610::`scalar deleting destructor'
FeslUnknown_00421610::FeslUnknown_00421610() {}

}
