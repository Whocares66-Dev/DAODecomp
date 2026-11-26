// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

class FeslBase_00AE1C00 {
public:
    virtual ~FeslBase_00AE1C00() {}
    virtual int vf04() = 0;
    virtual void* vf08(const char*) = 0;
    virtual void* vf0C(int) = 0;
    virtual void vf10(void*) = 0;

    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

class FeslUnknown_004235B0 : public FeslBase_00AE1C00 {
public:
    FeslUnknown_004235B0();
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
};

// Scalar deleting destructor of FeslUnknown_004235B0 (vftable 0x00AE32A4, base 0x00AE1C00, FESL operator delete).
// FUNCTION: 0x004235B0 Fesl::FeslUnknown_004235B0::`scalar deleting destructor'
FeslUnknown_004235B0::FeslUnknown_004235B0() {}

}
