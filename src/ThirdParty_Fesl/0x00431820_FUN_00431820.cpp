// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

struct FeslInner_00431820 {
    char pad00[0x74];
    int unk74;
};

struct FeslUnknown_00431820 {
    int unk00;
    FeslInner_00431820* inner;

    int FUN_00431820();
};

// Returns inner->unk74 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431820
int FeslUnknown_00431820::FUN_00431820() {
    if (inner != 0) {
        return inner->unk74;
    }
    return 0;
}
