struct FUN_00973DE0_Type {
    int data[23];
    FUN_00973DE0_Type(int, unsigned, int);
    FUN_00973DE0_Type(int, unsigned, int, int, unsigned);
};
struct FUN_00974610_Type {
    unsigned unk00, unk04, unk08;
    char pad0c[16];
    unsigned char unk1c;
    char pad1d;
    char unk1e[12];
    char unk2a[1];
    int FUN_009AF320();
    __forceinline bool IsCompact() const { return (unk00 >> 31) & 1; }
    __forceinline unsigned GetN() const { if (!IsCompact()) return unk08; unsigned n = unk08 & 0xffffff; if (n == 0xffffff) return -1; return n; }
    __forceinline unsigned GetCount() const { return IsCompact() ? unk1c : unk04; }
    __forceinline char* GetFirst() { return IsCompact() ? unk1e : unk2a; }
    FUN_00973DE0_Type FUN_00974610(int);
};
// Constructs a range using the compact or expanded representation.
// FUNCTION: 0x00974610
FUN_00973DE0_Type FUN_00974610_Type::FUN_00974610(int arg) {
    if (arg) {
        unsigned n = GetN();
        unsigned count = GetCount();
        char* first = GetFirst();
        return FUN_00973DE0_Type((int)first, count, FUN_009AF320(), arg, n);
    }
    unsigned count = GetCount();
    char* first = GetFirst();
    return FUN_00973DE0_Type((int)first, count, FUN_009AF320());
}
