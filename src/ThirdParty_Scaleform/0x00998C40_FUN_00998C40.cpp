// Candidate for 0x00998C40 FUN_00998C40. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ScaleformUnknown {
    int vptr;
    unsigned unk04;
    int pad08[12];
    unsigned unk38;
    bool FUN_009850D0();
    int FUN_00985120();
};

struct ScaleformUnknownHolder {
    int pad00[7];
    ScaleformUnknown embedded;
};

struct ScaleformUnknownOuter {
    int pad00[7];
    ScaleformUnknownHolder* volatile unk1C;
    unsigned FUN_00998C40(unsigned param_1);
};

// FUNCTION: 0x00998C40
unsigned ScaleformUnknownOuter::FUN_00998C40(unsigned param_1) {
    ScaleformUnknownHolder* holder = unk1C;
    if (holder != 0) {
        unsigned value = holder->embedded.FUN_00985120();
        if (value > 0) {
            ScaleformUnknownHolder* holder2 = unk1C;
            if (param_1 > *(unsigned*)((char*)holder2 + 0x38)) {
            value = holder2->embedded.FUN_00985120();
            return value + param_1;
            }
        }
    }
    return param_1;
}
