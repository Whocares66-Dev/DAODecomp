struct FxArrElem {
    int unk0, unk4, unk8;
    ~FxArrElem();
};
struct FxArrOwner {
    char pad0[0x10];
    FxArrElem elems[0x80];
    void FUN_00A0F5C0();
    ~FxArrOwner();
};
// Destroys the owner's elements after its cleanup call.
// FUNCTION: 0x00A0F6B0
FxArrOwner::~FxArrOwner() {
    FUN_00A0F5C0();
}
