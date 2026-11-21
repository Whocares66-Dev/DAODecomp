// Candidate for 0x00917520 FUN_00917520. Check: python tools/daocheck.py <this file>
// Assigns a ref-counted pointer pair from another RCPtr: copies the other's +4/+8 into this, after
// Assign() and the AddRef/Release bookkeeping.

#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)




struct RCPtr {
    void Assign(const RCPtr& other);
    char pad0[4];
    int unk4;
    GFxResource* unk8;
    RCPtr& FUN_00917520(const RCPtr& other);
};

// FUNCTION: 0x00917520
RCPtr& RCPtr::FUN_00917520(const RCPtr& other) {
    Assign(other);
    if (other.unk4 == 0 && other.unk8 != 0) {
        ((GRefCountBaseImpl*)other.unk8)->AddRef();
    }
    if (unk4 == 0 && unk8 != 0) {
        unk8->Release();
    }
    unk4 = other.unk4;
    unk8 = other.unk8;
    return *this;
}
