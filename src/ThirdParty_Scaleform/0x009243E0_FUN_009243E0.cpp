namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
    struct Element { int unk0; int unk4; int unk8; int unkC; };
    Element* data;
    unsigned size;
    unsigned capacity;
    void FUN_009229C0(unsigned);
    void FUN_009243E0(unsigned);
    __forceinline void ClearCapacity() {
        unsigned flags = capacity >> 30;
        if (flags) {
            bool fixed = ((flags >> 1) & 1) ? true : false;
            if (fixed) { if ((capacity & 0x3fffffff) > 0) return; }
            if (flags & 1) return;
        }
        (volatile unsigned&)capacity = capacity & 0xc0000000;
        Element* ptr = (Element* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};
// Resizes the array and initializes newly added entries.
// FUNCTION: 0x009243E0
void GFxArrayData::FUN_009243E0(unsigned n) {
    unsigned old = size;
    unsigned count = capacity & 0x3fffffff;
    size = n;
    if (!n) ClearCapacity();
    else if (n > count || n <= count / 2) FUN_009229C0(n + (n >> 2));
    for (unsigned i = old; i < n; ++i) {
        Element* p = data + i;
        if (p) p->unk4 = -1;
    }
}
