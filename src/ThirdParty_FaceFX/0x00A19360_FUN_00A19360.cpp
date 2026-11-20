struct FxElement { int pad[22]; void FUN_00A18F60(int, int); };
struct FxArray { int unk0; FxElement* unk4; int unk8; unsigned unkC; void FUN_00A19360(int, int); };
// Calls the operation on each 0x58-byte element.
// FUNCTION: 0x00A19360
void FxArray::FUN_00A19360(int a, int b) {
    unsigned i = 0;
    unsigned n = unkC;
    if (n > 0) {
        do {
            unk4[i].FUN_00A18F60(a, b);
            ++i;
        } while (--n != 0);
    }
}
