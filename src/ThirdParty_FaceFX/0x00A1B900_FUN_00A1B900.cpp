// Candidate for 0x00A1B900 FUN_00A1B900. Check: python tools/daocheck.py <this file>
// Destructor: runs the base-part call FUN_00A1B690 on this, then the compiler destroys the
// 0x800-element array of 12-byte elements at +0x10 (__ehvec_dtor).

struct FxArrElem {
    int a, b, c;
    ~FxArrElem();
};

struct FxArrOwner {
    char pad0[0x10];
    FxArrElem elems[0x800];
    void FUN_00A1B690();
    ~FxArrOwner();
};

// FUNCTION: 0x00A1B900
FxArrOwner::~FxArrOwner() {
    FUN_00A1B690();
}
