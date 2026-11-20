struct FUN_00985A50_this {
    int pad0[9];
    unsigned short unk24;
    char pad26[4];
    unsigned short unk2A;
    void Set(float value);
};
float FUN_00920110(float value);
// FUNCTION: 0x00985A50
void FUN_00985A50_this::Set(float value) {
    long converted = (long)FUN_00920110(value);
    unk2A |= 2;
    unk24 = (unsigned short)converted;
}
