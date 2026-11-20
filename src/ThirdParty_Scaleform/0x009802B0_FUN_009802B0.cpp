class RefObj;
class FreeListOwner {
public:
    int unk0;
    RefObj* unk4;
    void FUN_0097FFD0(RefObj**);
    void FUN_0097FE50(void*, unsigned);
};
class RefObj {
public:
    void* unk0;
    FreeListOwner* unk4;
    RefObj* unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};
// Releases a referenced object and returns this object to its owner's free list.
// FUNCTION: 0x009802B0
void RefObj::FUN_009802B0() {
    RefObj* ref = unk8;
    if (ref != this && ref && --ref->unkC == 0)
        ref->FUN_009802B0();
    RefObj* p = this;
    unk4->FUN_0097FFD0(&p);
    FreeListOwner* owner = unk4;
    if (unk0) {
        if (!(unk10 & 0x40000000))
            owner->FUN_0097FE50(unk0, unk14);
        unk0 = 0;
    }
    unk8 = owner->unk4;
    owner->unk4 = this;
}

