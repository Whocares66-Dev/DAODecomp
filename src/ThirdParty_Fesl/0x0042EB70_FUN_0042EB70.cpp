// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

struct FeslState_0042A150 {
    void FUN_0042A150();
    __forceinline ~FeslState_0042A150() {
        FUN_0042A150();
    }
    unsigned unk0;
    void* unk4;
    unsigned unk8;
    unsigned unkC;
};

namespace Fesl {

class FeslUnknown_0042EB70 {
public:
    FeslUnknown_0042EB70();
    virtual ~FeslUnknown_0042EB70() {}

    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }

    FeslState_0042A150 unk04;
};

// Scalar deleting destructor of FeslUnknown_0042EB70 (vftable 0x00AE4580, destroys +4 via FUN_0042A150, FESL operator delete).
// FUNCTION: 0x0042EB70 Fesl::FeslUnknown_0042EB70::`scalar deleting destructor'
FeslUnknown_0042EB70::FeslUnknown_0042EB70() {}

}
