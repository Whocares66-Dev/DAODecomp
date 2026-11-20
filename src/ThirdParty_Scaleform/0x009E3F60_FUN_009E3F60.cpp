struct Entry { int unk0, unk4, unk8; };
struct {
    char pad0[0x138];
    unsigned unk138;
    int unk13C;
    Entry* unk140;
    unsigned unk144;
    int unk148;
    Entry* unk14C;
    // Compares two indexed entries against a value.
    // FUNCTION: 0x009E3F60
    __declspec(noinline) int FUN_009E3F60(unsigned a, unsigned b, int value) {
        Entry* x = 0;
        Entry* y = 0;
        if (a < unk138) x = &unk140[a];
        if (b < unk144) y = &unk14C[b];
        if (x) {
            if (!y) goto second;
            if (x->unk8 == y->unk8) return 0;
        }
        if (y && y->unk8 == value) return 2;
    second:
        if (x && x->unk8 == value) return 3;
        return 0;
    }
} instance;

int invoke(unsigned a, unsigned b, int c) { return instance.FUN_009E3F60(a, b, c); }

