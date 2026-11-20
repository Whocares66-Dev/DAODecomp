struct FeslKey_0041D960 { char pad0[4]; signed char b4, b5; short s6; };
bool FUN_0041D960(const FeslKey_0041D960*, const FeslKey_0041D960*);
struct {
    unsigned char flags; char pad1[7]; signed char b8, b9; short sA; char padC[4]; FeslKey_0041D960 key;
    // Compares a key with the enabled bounds.
    // FUNCTION: 0x0041DD20
    __declspec(noinline) int FUN_0041DD20(const FeslKey_0041D960* p) {
        if (!p) return 2;
        if ((flags & 1) && (p->s6 < sA || (p->s6 == sA && (p->b4 < b8 || (p->b4 == b8 && p->b5 < b9))))) return -1;
        if ((flags & 2) && FUN_0041D960(p, &key)) return 1;
        return 0;
    }
} feslFilter;
int emit(const FeslKey_0041D960* p) { return feslFilter.FUN_0041DD20(p); }
