struct FxObject {
    int pad[11];
    void (__cdecl *unk2C)(float);
    float unk30;
    int unk34;
    float unk38, unk3C, unk40;
    FxObject* FUN_00A0E270(int);
};
void __cdecl FUN_00A0DEF0(FxObject*, int);
// Advances the progress counter and invokes its callback when the threshold is exceeded.
// FUNCTION: 0x00A0E270
FxObject* FxObject::FUN_00A0E270(int arg) {
    FUN_00A0DEF0(this, arg);
    if (unk2C) {
        ++unk34;
        float value = (float)unk34 / unk38;
        unk3C = value;
        if (value - unk40 >= unk30) {
            unk2C(value);
            unk40 = unk3C;
        }
    }
    return this;
}
