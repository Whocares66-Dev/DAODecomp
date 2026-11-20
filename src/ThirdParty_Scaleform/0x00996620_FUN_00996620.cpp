struct FUN_00996620_Class {
    char pad0[0x108];
    unsigned int unk108;
    char pad10C[0x42];
    unsigned char unk14E;
    void FUN_00995980();
    float FUN_00996620();
};

// Refreshes pending state and returns the unsigned value at offset 0x108 as a float.
// FUNCTION: 0x00996620
float FUN_00996620_Class::FUN_00996620() {
    if (unk14E & 3) {
        FUN_00995980();
        unk14E &= 0xfc;
    }
    if (unk108 > 0)
        return (float)unk108;
    return 0.0f;
}
