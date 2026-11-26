// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

struct FeslSub_00431850 {
    char pad00[0x10];
    int unk10;
};

struct FeslInner_00431850 {
    char pad00[0x7C];
    FeslSub_00431850* unk7C;
};

struct FeslUnknown_00431850 {
    int unk00;
    FeslInner_00431850* inner;

    int* FUN_00431850();
};

// Returns &inner->unk7C->unk10 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431850
int* FeslUnknown_00431850::FUN_00431850() {
    if (inner != 0) {
        return &inner->unk7C->unk10;
    }
    return 0;
}
