#include <stddef.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslAlloc.h"

namespace FESL {
void __cdecl Free(void* p, unsigned int size); // 0x0041CE30 (2-arg form used by operator delete)
}

struct FeslData_00431710 {
    void FUN_00431710(const char** strings, int count);
};

class FeslUnknown_004311C0 {
public:
    virtual ~FeslUnknown_004311C0() throw() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    static void operator delete(void* p, size_t size) { FESL::Free(p, (unsigned int)size); }
    int unk04;
    int unk08;
    int unk0C;
};

// Scalar deleting destructor of a 0x60-byte Fesl class (vftable 0x00AE4EA0).
class FeslUnknown_004337B0 : public FeslUnknown_004311C0 {
public:
    FeslUnknown_004337B0();
    virtual ~FeslUnknown_004337B0() throw() {
        if (unk10) {
            unk10->FUN_00431710(0, 0);
            Fesl::Allocator::GetInstance()->vf08_Free(unk10, 0);
        }
    }
    virtual void vf04();
    virtual void vf08();
    FeslData_00431710* unk10;
    char pad14[0x4C];
};

FeslUnknown_004337B0::FeslUnknown_004337B0() {}

// FUNCTION: 0x004337B0 FeslUnknown_004337B0::`scalar deleting destructor'
