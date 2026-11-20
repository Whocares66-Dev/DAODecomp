struct FUN_00996660_Object {
    char pad0[0x10c];
    int unk10C;
    char pad110[0x3e];
    unsigned char unk14E;
    void FUN_00995980();
    float FUN_00996660();
};
// FUNCTION: 0x00996660
float FUN_00996660_Object::FUN_00996660() {
    if (unk14E & 3) {
        FUN_00995980();
        unk14E &= 0xfc;
    }
    int value = unk10C;
    if ((unsigned)value > 0)
        return (float)(unsigned)value;
    return 0.0f;
}
