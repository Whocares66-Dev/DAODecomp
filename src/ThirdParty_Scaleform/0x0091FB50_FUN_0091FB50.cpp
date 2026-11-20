struct FUN_0091EEA0_type {
    int FUN_0090EEA0();
};

struct FUN_0091FB50_type {
    int pad0[5];
    FUN_0091EEA0_type sub;
    short pad1[10];
    unsigned short flags;
    int Test();
};

// Tests the flag at +0x2A and, when set, calls FUN_0090EEA0 on this+0x14.
// FUNCTION: 0x0091FB50
int FUN_0091FB50_type::Test() {
    if ((flags & 0x100) != 0) {
        if (sub.FUN_0090EEA0())
            return 1;
    }
    return 0;
}
