struct ScaleformObject {
    char pad0[0x60]; float unk60; float unk64; char pad68[2]; unsigned char flags6A;
    int FUN_0097B2A0(float x, float y);
};
// FUNCTION: 0x0097B2A0
int ScaleformObject::FUN_0097B2A0(float x, float y) {
    if ((flags6A & 0x0c) != 0 && x == unk60 && y == unk64) return 1;
    return 0;
}
