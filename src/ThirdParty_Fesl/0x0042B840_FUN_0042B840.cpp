// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslBase1_0042B840 {
public:
    virtual ~FeslBase1_0042B840() {}
};

class FeslBase2_0042B840 {
public:
    virtual ~FeslBase2_0042B840() {}
};

class FeslUnknown_0042B840 : public FeslBase1_0042B840, public FeslBase2_0042B840 {
public:
    FeslUnknown_0042B840();

    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

// Scalar deleting destructor of FeslUnknown_0042B840 (two bases with vftable 0x00AE4B7C, FESL operator delete).
// FUNCTION: 0x0042B840 Fesl::FeslUnknown_0042B840::`scalar deleting destructor'
FeslUnknown_0042B840::FeslUnknown_0042B840() {}

}
