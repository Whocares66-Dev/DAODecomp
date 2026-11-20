// Copies three 32-bit fields at offsets 0x28, 0x20, and 0x24 to output pointers.
struct FUN_0041F1B0 {
    int pad00[8];
    int unk20;
    int unk24;
    int unk28;
    void Copy(int* out28, int* out20, int* out24);
};

// FUNCTION: 0x0041F1B0
void FUN_0041F1B0::Copy(int* out28, int* out20, int* out24) {
    *out28 = unk28;
    *out20 = unk20;
    *out24 = unk24;
}
