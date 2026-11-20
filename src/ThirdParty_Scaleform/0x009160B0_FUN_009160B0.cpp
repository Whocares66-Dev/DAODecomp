namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct FUN_00916630_Stream {
    char pad0[0x15]; bool unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34;
    void FUN_00915D20();
    char* FUN_009160B0();
};
// Reads a length-prefixed string into allocated memory.
// FUNCTION: 0x009160B0
char* FUN_00916630_Stream::FUN_009160B0() {
    int available = unk2C - unk28;
    unk15 = 0;
    if (available < 1) FUN_00915D20();
    int pos = unk28;
    unsigned char c = unk34[pos];
    unk28 = pos + 1;
    int n = c;
    if (n <= 0) return 0;
    char* out = (char*)GMemory::Alloc(n + 1);
    int i = 0;
    while (i < n) {
        int available = unk2C - unk28;
        unk15 = 0;
        if (available < 1) FUN_00915D20();
        int pos = unk28;
        char c = unk34[pos];
        unk28 = pos + 1;
        out[i++] = c;
    }
    out[i] = 0;
    return out;
}
