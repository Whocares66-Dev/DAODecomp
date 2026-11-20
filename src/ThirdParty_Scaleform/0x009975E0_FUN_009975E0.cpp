struct Layout {
    void* entries; unsigned count; char pad08[12]; unsigned index; char pad18[0x5c]; unsigned char flags;
    unsigned FUN_009AF500();
    bool FUN_009AF570(unsigned, float);
};

struct ScaleformObject {
    char pad[0x2c]; Layout layout;
    bool ProcessFlags();
    unsigned FUN_009975E0();
};
// Finds the last entry fitting within the current layout range.

__forceinline bool valid(Layout* p, unsigned i) { return i < p->count && (int)i >= 0; }
__forceinline unsigned work(ScaleformObject* obj) {
    obj->ProcessFlags();
    obj = (ScaleformObject*)((char*)obj + 0x2c);
    Layout* p = (Layout*)obj;
    float offset = -(float)p->FUN_009AF500();

    unsigned char flag = (p->flags >> 2) & 1;
    unsigned result = 0;
    unsigned i = p->index;
    while (valid(p, i)) {
        if (!flag && !p->FUN_009AF570(i, offset)) break;
        result = i;
        if (i >= p->count) break;
        ++i;
    }
    return result;
}


// FUNCTION: 0x009975E0
unsigned ScaleformObject::FUN_009975E0() { return work(this); }


