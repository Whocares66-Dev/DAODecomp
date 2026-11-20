struct FeslObject {
    char pad0[0x2c];
    int unk2C;
    int unk30;
    int unk34;
    // FUNCTION: 0x0041F1F0
    void FUN_0041F1F0(int* out1, int* out2, int* out3);
};
void FeslObject::FUN_0041F1F0(int* out1, int* out2, int* out3) {
    *out1 = unk34;
    *out2 = unk2C;
    *out3 = unk30;
}
