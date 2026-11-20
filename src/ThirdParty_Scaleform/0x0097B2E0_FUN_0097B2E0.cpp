struct FUN_0097B2E0_Class {
    int pad0[24]; float unk60; float unk64; unsigned short unk68; unsigned char unk6A;
    void FUN_0097B2E0(float a, float b, bool flag);
};
// FUNCTION: 0x0097B2E0
void FUN_0097B2E0_Class::FUN_0097B2E0(float a, float b, bool flag) {
    unk60 = a;
    unk6A = (flag ? 8 : 4) | (unk6A & 0xF3);
    unk64 = b;
}
