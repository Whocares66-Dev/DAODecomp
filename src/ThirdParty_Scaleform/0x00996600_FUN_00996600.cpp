struct GFxUnknown {
    int pad0[0x40 / 4];
    int value;
    char pad44[0x10a];
    unsigned char flags;
    void Refresh();
    int FUN_00996600();
};
// FUNCTION: 0x00996600
int GFxUnknown::FUN_00996600() {
    if ((flags & 3) != 0) {
        Refresh();
        flags &= 0xfc;
    }
    return value;
}
