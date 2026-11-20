struct UnknownScaleformObject {
    int pad00[24];
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    void FUN_009E1F50(int, int, int, int);
    void FUN_009E2490();
};

// Forwards four fields to FUN_009E1F50, then shifts two stored values.
// FUNCTION: 0x009E2490 FUN_009E2490
void UnknownScaleformObject::FUN_009E2490() {
    FUN_009E1F50(unk68, unk6C, unk60, unk64);
    unk68 = unk60;
    unk6C = unk64;
}
