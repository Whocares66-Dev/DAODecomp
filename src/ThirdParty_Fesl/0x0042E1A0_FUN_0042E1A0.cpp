// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_00429940 {
public:
    FeslUnknown_00429940();
    virtual ~FeslUnknown_00429940();

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_00429940 (vftable 0x00AE4124; calls 0x00429940).
// FUNCTION: 0x0042E1A0 Fesl::FeslUnknown_00429940::`scalar deleting destructor'
FeslUnknown_00429940::FeslUnknown_00429940() {}

}
