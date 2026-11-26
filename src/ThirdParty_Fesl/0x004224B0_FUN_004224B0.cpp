// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslBase_00AE5558 {
public:
    virtual ~FeslBase_00AE5558() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C();

    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

class FeslUnknown_004224B0 : public FeslBase_00AE5558 {
public:
    FeslUnknown_004224B0();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
};

// Scalar deleting destructor of FeslUnknown_004224B0 (vftable 0x00AE1A28, base 0x00AE5558, FESL operator delete).
// FUNCTION: 0x004224B0 Fesl::FeslUnknown_004224B0::`scalar deleting destructor'
FeslUnknown_004224B0::FeslUnknown_004224B0() {}

}
