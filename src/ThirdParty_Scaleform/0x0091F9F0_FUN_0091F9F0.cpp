struct ScaleformUnknown {
    void FUN_0091F9F0(unsigned char value);
    void FUN_00983360();
    unsigned char unk0;
    unsigned char pad1[3];
    unsigned char unk4;
};
// FUNCTION: 0x0091F9F0
void ScaleformUnknown::FUN_0091F9F0(unsigned char value) {
    FUN_00983360();
    unk0 = 2;
    unk4 = value;
}
