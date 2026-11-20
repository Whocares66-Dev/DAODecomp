// Candidate for 0x004D50E0 FUN_004D50E0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Stand-in: four dwords; the setter zeroes the first, second and fourth when the range is out of bounds.
struct RangeSpan {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    RangeSpan* Set(int a1, int a2, int a3, int a4);
};

// FUNCTION: 0x004D50E0
RangeSpan* RangeSpan::Set(int a1, int a2, int a3, int a4) {
    unk0 = a1;
    unk4 = a2;
    unk8 = a3;
    unkC = a4;
    if ((unsigned)a4 > (unsigned)(a1 + a2) || (unsigned)a4 <= (unsigned)a1) {
        unk0 = 0;
        unk4 = 0;
        unkC = 0;
    }
    return this;
}
