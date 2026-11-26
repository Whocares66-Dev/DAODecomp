// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslUnknown_00431180 {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual ~FeslUnknown_00431180() {}
};

class FeslUnknown_00421660 : public FeslUnknown_00431180 {
public:
    FeslUnknown_00421660();
    virtual ~FeslUnknown_00421660() {}
    virtual void vf0C();

    static void operator delete(void* p) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_00421660 (vftable 0x00AE282C, base 0x00AE4B7C, slot 2).
// FUNCTION: 0x00421660 Fesl::FeslUnknown_00421660::`scalar deleting destructor'
FeslUnknown_00421660::FeslUnknown_00421660() {}

}
