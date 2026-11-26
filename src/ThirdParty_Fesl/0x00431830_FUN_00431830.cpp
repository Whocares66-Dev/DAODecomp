// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

struct FeslInner_00431830 {
    char pad00[0x78];
    int unk78;
};

struct FeslUnknown_00431830 {
    int unk00;
    FeslInner_00431830* inner;

    int FUN_00431830();
};

// Returns inner->unk78 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431830
int FeslUnknown_00431830::FUN_00431830() {
    if (inner != 0) {
        return inner->unk78;
    }
    return 0;
}
