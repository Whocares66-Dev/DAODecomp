float FUN_00920110(float);
struct FUN_009235F0_Type {
    char pad0[0x2c]; float unk2C; unsigned int unk30; char pad34[0x1c]; unsigned short unk50;
    void FUN_009235F0();
};
// Sets color, a converted value, and flags.
// FUNCTION: 0x009235F0
void FUN_009235F0_Type::FUN_009235F0() {
    volatile unsigned char color[4];
    unk50 |= 0x800;
    color[2] = 0; color[1] = 0; color[0] = 0; color[3] = 255;
    unk30 = *(unsigned int*)color;
    unk2C = FUN_00920110(12.0f);
    unk50 |= 0x528;
}
