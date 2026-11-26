// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_00433E80 (base vftable 0x00AE4B64, custom FESL::Free operator delete).
#include <stddef.h>

namespace FESL {
void __cdecl Free(void* p, unsigned int size);
}

struct FeslBase_00AE4B64 {
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual ~FeslBase_00AE4B64() {}
    static void operator delete(void* p, size_t size) {
        FESL::Free(p, size);
    }
};

struct FeslArrayHolder_00433800 {
    void FUN_00433800();
    __forceinline ~FeslArrayHolder_00433800() { FUN_00433800(); }
    void* array;
};

struct FeslUnknown_00433E80 : FeslBase_00AE4B64, FeslArrayHolder_00433800 {
    FeslUnknown_00433E80() {}
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
};

// Destroys secondary base at +4 via FUN_00433800, restores base vftable 0x00AE4B64, and calls FESL::Free(this, 8) if bit 0 is set.
// FUNCTION: 0x00433E80 FeslUnknown_00433E80::`scalar deleting destructor'
FeslUnknown_00433E80* Emit_00433E80() {
    return new FeslUnknown_00433E80;
}
